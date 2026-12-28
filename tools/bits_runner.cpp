// Validates the bit reading primitives (Phase 2, batch 1) against the exe originals.
// Usage: bits_runner <exe> [N] [--seed S]
// Compile (from the root): g++ -std=c++20 -O2 -Iinclude tools/bits_runner.cpp src/portable/bits.cpp
#include "d3priv/bits.hpp"

#include <sys/mman.h>

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iterator>
#include <random>
#include <vector>

using d3priv::BitStream;
using d3priv::BitStreamVtbl;
using d3priv::CampoDesc;

namespace {

constexpr std::uint64_t kBase = 0x140000000ull;
constexpr std::uint64_t kVtbl = 0x14105af38ull;
constexpr std::uint64_t kLog = 0x140170f40ull;
constexpr std::size_t kBuf = 128;
constexpr std::size_t kOut = 64;

std::uint64_t g_orig_log = 0;
int __attribute__((ms_abi)) log_stub(void*, void*, void*, void*) {
    ++g_orig_log;
    return 0;
}

struct Arena {
    char* base = nullptr;
    void* at(std::uint64_t va) const { return base + (va - kBase); }

    bool carrega(const char* caminho) {
        std::ifstream f(caminho, std::ios::binary);
        std::vector<char> d((std::istreambuf_iterator<char>(f)), {});
        if (d.size() < 0x40) return false;
        auto r = [&](std::size_t o) {
            std::uint32_t x;
            std::memcpy(&x, &d[o], 4);
            return x;
        };
        const std::size_t pe = r(0x3c), op = pe + 24;
        std::uint16_t ns, so;
        std::memcpy(&ns, &d[pe + 6], 2);
        std::memcpy(&so, &d[pe + 20], 2);
        void* m = mmap(reinterpret_cast<void*>(kBase), r(op + 56), PROT_READ | PROT_WRITE,
                       MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
        if (m != reinterpret_cast<void*>(kBase)) return false;
        base = static_cast<char*>(m);
        for (int i = 0; i < ns; i++) {
            const std::size_t s = op + so + 40 * i;
            std::memcpy(base + r(s + 12), &d[r(s + 20)], std::min(r(s + 8), r(s + 16)));
        }
        // redirects the log 0x140170f40 to the stub: movabs rax,imm64; jmp rax
        unsigned char* p = reinterpret_cast<unsigned char*>(at(kLog));
        std::uint64_t alvo = reinterpret_cast<std::uint64_t>(&log_stub);
        p[0] = 0x48;
        p[1] = 0xB8;
        std::memcpy(p + 2, &alvo, 8);
        p[10] = 0xFF;
        p[11] = 0xE0;
        return mprotect(base, r(op + 56), PROT_READ | PROT_EXEC) == 0;
    }
};

Arena ar;
const BitStreamVtbl* g_vtbl;

template <class Fn>
Fn orig(std::uint64_t va) {
    return reinterpret_cast<Fn>(ar.at(va));
}

struct Rng {
    std::mt19937_64 g;
    explicit Rng(std::uint64_t s) : g(s) {}
    std::uint64_t u() { return g(); }
    std::size_t nbytes() { return g() % 65; }
    void fill(std::uint8_t* b, std::size_t n) {
        for (std::size_t i = 0; i < n; i++) b[i] = static_cast<std::uint8_t>(g());
    }
    std::uint32_t floatbits() {
        static const std::uint32_t esp[] = {0, 0x80000000, 0x3f800000, 0xbf800000, 0x7f800000,
                                            0xff800000, 0x7fc00000, 0x7f800001, 1, 0x807fffff,
                                            0x7f7fffff, 0x34000000, 0x00800000, 0x477fff00};
        return (g() & 1) ? esp[g() % 14] : static_cast<std::uint32_t>(g());
    }
};

long g_difs = 0;
long g_casos = 0;

void falha(const char* fn, const char* campo, std::uint64_t seed_caso) {
    if (g_difs < 8)
        std::printf("  DIF %s [%s] caso=%llu\n", fn, campo, (unsigned long long)seed_caso);
    ++g_difs;
}

// compares return + output + stream state + log; records 1 diff per case
bool cmp(const char* fn, std::uint64_t id, int ro, int rn, const BitStream& so, const BitStream& sn,
         const void* oo, const void* on, std::size_t nout, std::uint64_t logo) {
    ++g_casos;
    bool ok = true;
    if (ro != rn) {
        falha(fn, "ret", id);
        ok = false;
    }
    if (so.pos_bits != sn.pos_bits || so.limite_bits != sn.limite_bits || so.dados != sn.dados) {
        if (ok) falha(fn, "stream", id);
        ok = false;
    }
    if (nout && std::memcmp(oo, on, nout) != 0) {
        if (ok) falha(fn, "out", id);
        ok = false;
    }
    if (logo != d3priv::g_bits_log_range) {
        if (ok) falha(fn, "log", id);
        ok = false;
    }
    return ok;
}

void reset_log() {
    g_orig_log = 0;
    d3priv::g_bits_log_range = 0;
}

void prep(BitStream& s, const std::uint8_t* buf, std::size_t n) {
    s.vtbl = g_vtbl;
    d3priv::bits_iniciar(&s, buf, n);
}

void run(long N, std::uint64_t seed) {
    Rng rng(seed);

    using FIni = void(__attribute__((ms_abi))*)(BitStream*, const std::uint8_t*, std::uint64_t);
    using FAl = int(__attribute__((ms_abi))*)(BitStream*);
    using FN = int(__attribute__((ms_abi))*)(BitStream*, std::uint32_t*, std::uint64_t);
    using FBool = int(__attribute__((ms_abi))*)(BitStream*, std::int32_t*);
    using F64 = int(__attribute__((ms_abi))*)(BitStream*, std::uint64_t*, std::uint64_t);
    using FBlob = int(__attribute__((ms_abi))*)(BitStream*, std::uint8_t*, std::uint64_t);
    using FStr = int(__attribute__((ms_abi))*)(BitStream*, char*, std::uint64_t);
    using FHalf = float(__attribute__((ms_abi))*)(const std::uint16_t*);
    using FInt = int(__attribute__((ms_abi))*)(std::int32_t*, const CampoDesc*, BitStream*);
    using FFloat = int(__attribute__((ms_abi))*)(float*, const CampoDesc*, BitStream*);

    auto o_ini = orig<FIni>(0x14018a040);
    auto o_al = orig<FAl>(0x140189c80);
    auto o_ca0 = orig<FN>(0x140189ca0);
    auto o_d40 = orig<FN>(0x140189d40);
    auto o_bool = orig<FBool>(0x140189ea0);
    auto o_64 = orig<F64>(0x140189fa0);
    auto o_blob = orig<FBlob>(0x140189ed0);
    auto o_str = orig<FStr>(0x140189db0);
    auto o_half = orig<FHalf>(0x140189bc0);
    auto o_int = orig<FInt>(0x140188b80);
    auto o_float = orig<FFloat>(0x1401889a0);

    std::uint8_t buf[kBuf];

    // start
    for (long i = 0; i < N; i++) {
        std::size_t n = rng.nbytes();
        BitStream so, sn;
        so.vtbl = sn.vtbl = g_vtbl;
        so.pos_bits = sn.pos_bits = 0xdead;
        so.limite_bits = sn.limite_bits = 0xbeef;
        reset_log();
        o_ini(&so, buf, n);
        d3priv::bits_iniciar(&sn, buf, n);
        cmp("iniciar", i, 0, 0, so, sn, nullptr, nullptr, 0, g_orig_log);
    }

    // align
    for (long i = 0; i < N; i++) {
        std::size_t n = rng.nbytes();
        rng.fill(buf, n);
        BitStream so, sn;
        prep(so, buf, n);
        prep(sn, buf, n);
        so.pos_bits = sn.pos_bits = rng.u() % (n * 8 + 17);
        reset_log();
        int ro = o_al(&so);
        int rn = d3priv::bits_alinhar_byte(&sn);
        cmp("alinhar", i, ro, rn, so, sn, nullptr, nullptr, 0, g_orig_log);
    }

    auto leitura = [&](const char* nm, auto of, auto nf, int modo) {
        for (long i = 0; i < N; i++) {
            std::size_t n = rng.nbytes();
            rng.fill(buf, n);
            BitStream so, sn;
            prep(so, buf, n);
            prep(sn, buf, n);
            std::uint64_t p = rng.u() % (n * 8 + 17);
            so.pos_bits = sn.pos_bits = p;
            std::uint64_t nb;
            if (modo == 0)
                nb = rng.u() % 33;  // ca0: 0..32
            else if (modo == 1)
                nb = (rng.u() % 5) * 8;  // d40: 0,8,16,24,32
            else
                nb = rng.u() % 65;  // 64: 0..64
            std::uint8_t oo[8], on[8];
            std::memset(oo, 0xA5, 8);
            std::memset(on, 0xA5, 8);
            reset_log();
            int ro, rn;
            if (modo == 2) {
                ro = reinterpret_cast<F64>(of)(&so, reinterpret_cast<std::uint64_t*>(oo), nb);
                rn = reinterpret_cast<decltype(d3priv::bits_ler64)*>(nf)(
                    &sn, reinterpret_cast<std::uint64_t*>(on), nb);
            } else {
                ro = reinterpret_cast<FN>(of)(&so, reinterpret_cast<std::uint32_t*>(oo), nb);
                rn = reinterpret_cast<decltype(d3priv::bits_ler)*>(nf)(
                    &sn, reinterpret_cast<std::uint32_t*>(on), nb);
            }
            cmp(nm, i, ro, rn, so, sn, oo, on, 8, g_orig_log);
        }
    };
    leitura("ca0", o_ca0, &d3priv::bits_ler, 0);
    leitura("d40", o_d40, &d3priv::bits_ler_bytes_be, 1);
    // d40 with n not a multiple of 8
    for (long i = 0; i < N; i++) {
        std::size_t n = rng.nbytes();
        rng.fill(buf, n);
        BitStream so, sn;
        prep(so, buf, n);
        prep(sn, buf, n);
        std::uint64_t p = rng.u() % (n * 8 + 17);
        so.pos_bits = sn.pos_bits = p;
        std::uint64_t nb = rng.u() % 40;
        std::uint8_t oo[8], on[8];
        std::memset(oo, 0xA5, 8);
        std::memset(on, 0xA5, 8);
        reset_log();
        int ro = o_d40(&so, reinterpret_cast<std::uint32_t*>(oo), nb);
        int rn = d3priv::bits_ler_bytes_be(&sn, reinterpret_cast<std::uint32_t*>(on), nb);
        cmp("d40x", i, ro, rn, so, sn, oo, on, 8, g_orig_log);
    }
    leitura("fa0", o_64, &d3priv::bits_ler64, 2);

    // bool
    for (long i = 0; i < N; i++) {
        std::size_t n = rng.nbytes();
        rng.fill(buf, n);
        BitStream so, sn;
        prep(so, buf, n);
        prep(sn, buf, n);
        std::uint64_t p = rng.u() % (n * 8 + 17);
        so.pos_bits = sn.pos_bits = p;
        std::int32_t oo = -559038737, on = -559038737;
        reset_log();
        int ro = o_bool(&so, &oo);
        int rn = d3priv::bits_ler_bool(&sn, &on);
        cmp("bool", i, ro, rn, so, sn, &oo, &on, 4, g_orig_log);
    }

    // blob and string
    for (long i = 0; i < N; i++) {
        std::size_t n = rng.nbytes();
        rng.fill(buf, n);
        BitStream so, sn;
        prep(so, buf, n);
        prep(sn, buf, n);
        std::uint64_t p = rng.u() % (n * 8 + 17);
        so.pos_bits = sn.pos_bits = p;
        std::uint64_t len = rng.u() % 33;
        std::uint8_t oo[kOut + 1], on[kOut + 1];
        std::memset(oo, 0xA5, kOut + 1);
        std::memset(on, 0xA5, kOut + 1);
        reset_log();
        int ro = o_blob(&so, oo, len);
        int rn = d3priv::bits_ler_blob(&sn, on, len);
        cmp("blob", i, ro, rn, so, sn, oo, on, kOut + 1, g_orig_log);
    }
    for (long i = 0; i < N; i++) {
        std::size_t n = rng.nbytes();
        rng.fill(buf, n);
        // bias: plant zero sometimes
        if ((rng.u() & 3) == 0 && n > 0) buf[rng.u() % n] = 0;
        BitStream so, sn;
        prep(so, buf, n);
        prep(sn, buf, n);
        std::uint64_t p = (rng.u() % (n + 2)) * 8;  // aligned, string really aligns
        so.pos_bits = sn.pos_bits = p;
        std::uint64_t len = rng.u() % 33;
        char oo[kOut + 1], on[kOut + 1];
        std::memset(oo, 0xA5, kOut + 1);
        std::memset(on, 0xA5, kOut + 1);
        reset_log();
        int ro = o_str(&so, oo, len);
        int rn = d3priv::bits_ler_string(&sn, on, len);
        cmp("string", i, ro, rn, so, sn, oo, on, kOut + 1, g_orig_log);
    }

    // exhaustive half
    for (std::uint32_t h = 0; h < 0x10000; h++) {
        std::uint16_t hv = static_cast<std::uint16_t>(h);
        reset_log();
        float fo = o_half(&hv);
        float fn = d3priv::half_para_float(&hv);
        ++g_casos;
        if (std::memcmp(&fo, &fn, 4) != 0) falha("half", "bits", h);
    }

    // int_minmax and float
    for (long i = 0; i < N; i++) {
        std::size_t n = rng.nbytes();
        rng.fill(buf, n);
        BitStream so, sn;
        prep(so, buf, n);
        prep(sn, buf, n);
        std::uint64_t p = rng.u() % (n * 8 + 17);
        so.pos_bits = sn.pos_bits = p;
        CampoDesc d;
        std::memset(&d, 0, sizeof d);
        d.bits = static_cast<std::int16_t>(rng.u() % 33);
        d.flags = static_cast<unsigned char>(rng.u() & 0x90);  // 0x10 and/or 0x80 (ignored in int)
        d.min_i = static_cast<std::int32_t>(rng.u());
        d.max_i = static_cast<std::int32_t>(rng.u());
        if (rng.u() & 1) {  // sometimes min<=max coherent
            if (d.min_i > d.max_i) std::swap(d.min_i, d.max_i);
        }
        std::int32_t oo = -1, on = -1;
        reset_log();
        int ro = o_int(&oo, &d, &so);
        int rn = d3priv::bits_ler_int_minmax(&on, &d, &sn);
        cmp("int", i, ro, rn, so, sn, &oo, &on, 4, g_orig_log);
    }
    for (long i = 0; i < N; i++) {
        std::size_t n = rng.nbytes();
        rng.fill(buf, n);
        BitStream so, sn;
        prep(so, buf, n);
        prep(sn, buf, n);
        std::uint64_t p = rng.u() % (n * 8 + 17);
        so.pos_bits = sn.pos_bits = p;
        CampoDesc d;
        std::memset(&d, 0, sizeof d);
        bool half = rng.u() & 1;
        d.bits = half ? 16 : 32;
        d.flags = (half ? 0x80 : 0) | ((rng.u() & 1) ? 0x10 : 0);
        std::uint32_t mn = rng.floatbits(), mx = rng.floatbits();
        std::memcpy(&d.min_i, &mn, 4);
        std::memcpy(&d.max_i, &mx, 4);
        float oo = 1.0f, on = 1.0f;
        reset_log();
        int ro = o_float(&oo, &d, &so);
        int rn = d3priv::bits_ler_float(&on, &d, &sn);
        cmp("float", i, ro, rn, so, sn, &oo, &on, 4, g_orig_log);
    }

    // Batch 2: scalar clones of slot +0x108 (self ignored in the scalars).
    using FcF = int(__attribute__((ms_abi))*)(void*, float*, const CampoDesc*, BitStream*);
    using FcI = int(__attribute__((ms_abi))*)(void*, std::int32_t*, const CampoDesc*, BitStream*);
    using FcU = int(__attribute__((ms_abi))*)(void*, std::uint32_t*, const CampoDesc*, BitStream*);
    using FcB = int(__attribute__((ms_abi))*)(void*, std::uint8_t*, const CampoDesc*, BitStream*);
    using FcW = int(__attribute__((ms_abi))*)(void*, std::uint16_t*, const CampoDesc*, BitStream*);
    using Fc64 = int(__attribute__((ms_abi))*)(void*, std::int64_t*, const CampoDesc*, BitStream*);

    auto gen_df = [&](CampoDesc& d) {
        std::memset(&d, 0, sizeof d);
        bool half = rng.u() & 1;
        d.bits = half ? 16 : 32;
        d.flags = (half ? 0x80 : 0) | ((rng.u() & 1) ? 0x10 : 0);
        std::uint32_t mn = rng.floatbits(), mx = rng.floatbits();
        std::memcpy(&d.min_i, &mn, 4);
        std::memcpy(&d.max_i, &mx, 4);
    };
    auto gen_di = [&](CampoDesc& d) {
        std::memset(&d, 0, sizeof d);
        d.bits = static_cast<std::int16_t>(rng.u() % 33);
        d.flags = static_cast<unsigned char>(rng.u() & 0x10);
        d.min_i = static_cast<std::int32_t>(rng.u());
        d.max_i = static_cast<std::int32_t>(rng.u());
        if ((rng.u() & 1) && d.min_i > d.max_i) std::swap(d.min_i, d.max_i);
    };

    auto clone_fp = [&](const char* nm, std::uint64_t va, int kind) {
        for (long i = 0; i < N; i++) {
            std::size_t n = rng.nbytes();
            rng.fill(buf, n);
            BitStream so, sn;
            prep(so, buf, n);
            prep(sn, buf, n);
            std::uint64_t p = rng.u() % (n * 8 + 17);
            so.pos_bits = sn.pos_bits = p;
            CampoDesc d;
            std::uint8_t oo[8], on[8];
            std::memset(oo, 0xA5, 8);
            std::memset(on, 0xA5, 8);
            reset_log();
            int ro = 0, rn = 0;
            std::size_t nout = 4;
            if (kind == 0) {  // float (with half)
                gen_df(d);
                ro = orig<FcF>(va)(&so, reinterpret_cast<float*>(oo), &d, &so);
                rn = d3priv::dt_float(&sn, reinterpret_cast<float*>(on), &d, &sn);
            } else if (kind == 6) {  // raw float (without half; 732150)
                std::memset(&d, 0, sizeof d);
                d.bits = 32;
                d.flags = (rng.u() & 1) ? 0x10 : 0;
                std::uint32_t mn = rng.floatbits(), mx = rng.floatbits();
                std::memcpy(&d.min_i, &mn, 4);
                std::memcpy(&d.max_i, &mx, 4);
                ro = orig<FcF>(va)(&so, reinterpret_cast<float*>(oo), &d, &so);
                rn = d3priv::dt_float_raw(&sn, reinterpret_cast<float*>(on), &d, &sn);
            } else if (kind == 1) {  // int32
                gen_di(d);
                ro = orig<FcI>(va)(&so, reinterpret_cast<std::int32_t*>(oo), &d, &so);
                rn = d3priv::dt_int(&sn, reinterpret_cast<std::int32_t*>(on), &d, &sn);
            } else if (kind == 2) {  // uint without minmax
                gen_di(d);
                d.flags = static_cast<unsigned char>(rng.u() & 0xff);
                ro = orig<FcU>(va)(&so, reinterpret_cast<std::uint32_t*>(oo), &d, &so);
                rn = d3priv::dt_uint_sem_minmax(&sn, reinterpret_cast<std::uint32_t*>(on), &d, &sn);
            } else if (kind == 3) {  // byte
                gen_di(d);
                nout = 1;
                ro = orig<FcB>(va)(&so, reinterpret_cast<std::uint8_t*>(oo), &d, &so);
                rn = d3priv::dt_byte(&sn, reinterpret_cast<std::uint8_t*>(on), &d, &sn);
            } else if (kind == 4) {  // word
                gen_di(d);
                nout = 2;
                ro = orig<FcW>(va)(&so, reinterpret_cast<std::uint16_t*>(oo), &d, &so);
                rn = d3priv::dt_word(&sn, reinterpret_cast<std::uint16_t*>(on), &d, &sn);
            } else {  // int64
                std::memset(&d, 0, sizeof d);
                d.bits = static_cast<std::int16_t>(rng.u() % 65);
                d.flags = static_cast<unsigned char>(rng.u() & 0x10);
                std::uint64_t mn = rng.u(), mx = rng.u();
                std::memcpy(&d.min_i, &mn, 8);
                std::memcpy(reinterpret_cast<char*>(&d.min_i) + 8, &mx, 8);
                nout = 8;
                ro = orig<Fc64>(va)(&so, reinterpret_cast<std::int64_t*>(oo), &d, &so);
                rn = d3priv::dt_int64(&sn, reinterpret_cast<std::int64_t*>(on), &d, &sn);
            }
            cmp(nm, i, ro, rn, so, sn, oo, on, nout, g_orig_log);
        }
    };
    clone_fp("dt_float:6f7eb0", 0x1406f7eb0, 0);
    clone_fp("dt_float_raw:732150", 0x140732150, 6);
    clone_fp("dt_int:6f8290", 0x1406f8290, 1);
    clone_fp("dt_int:6f8000", 0x1406f8000, 1);
    clone_fp("dt_uint:6f8330", 0x1406f8330, 2);
    clone_fp("dt_byte:6f7ed0", 0x1406f7ed0, 3);
    clone_fp("dt_word:6f8460", 0x1406f8460, 4);
    clone_fp("dt_int64:6f81f0", 0x1406f81f0, 5);

    // DT_FLAG (6f8190): reads 1 bit, sets/clears bit flag_bit(+0x60) of *out
    {
        using Ff = int(__attribute__((ms_abi))*)(void*, std::uint32_t*, const CampoDesc*, BitStream*);
        for (long i = 0; i < N; i++) {
            std::size_t n = rng.nbytes();
            rng.fill(buf, n);
            BitStream so, sn;
            prep(so, buf, n);
            prep(sn, buf, n);
            std::uint64_t p = rng.u() % (n * 8 + 17);
            so.pos_bits = sn.pos_bits = p;
            CampoDesc d;
            std::memset(&d, 0, sizeof d);
            d.flag_bit = static_cast<std::uint32_t>(rng.u() % 40);
            std::uint32_t oo = static_cast<std::uint32_t>(rng.u()), on = oo;
            reset_log();
            int ro = orig<Ff>(0x1406f8190)(&so, &oo, &d, &so);
            int rn = d3priv::dt_flag(&sn, &on, &d, &sn);
            cmp("dt_flag:6f8190", i, ro, rn, so, sn, &oo, &on, 4, g_orig_log);
        }
    }

    // DT_CHARARRAY (6f7f60): len=ca0(bits); if len>=max_count(+0x44) error 2; otherwise blob(len)
    {
        using Fca = int(__attribute__((ms_abi))*)(void*, char*, const CampoDesc*, BitStream*);
        for (long i = 0; i < N; i++) {
            std::size_t n = rng.nbytes();
            rng.fill(buf, n);
            BitStream so, sn;
            prep(so, buf, n);
            prep(sn, buf, n);
            std::uint64_t p = rng.u() % (n * 8 + 17);
            so.pos_bits = sn.pos_bits = p;
            CampoDesc d;
            std::memset(&d, 0, sizeof d);
            d.bits = static_cast<std::int16_t>(rng.u() % 33);
            d.max_count = static_cast<std::int32_t>(rng.u() % 66);
            char oo[160], on[160];
            std::memset(oo, 0xA5, 160);
            std::memset(on, 0xA5, 160);
            reset_log();
            int ro = orig<Fca>(0x1406f7f60)(&so, oo, &d, &so);
            int rn = d3priv::dt_chararray(&sn, on, &d, &sn);
            cmp("dt_chararray:6f7f60", i, ro, rn, so, sn, oo, on, 128, g_orig_log);
        }
    }

    // sequences: 1..16 leaf operations on the same stream
    for (long i = 0; i < N; i++) {
        std::size_t n = rng.nbytes();
        rng.fill(buf, n);
        BitStream so, sn;
        prep(so, buf, n);
        prep(sn, buf, n);
        int ops = 1 + rng.u() % 16;
        bool quebrou = false;
        for (int k = 0; k < ops && !quebrou; k++) {
            int op = rng.u() % 4;
            std::uint8_t oo[8], on[8];
            std::memset(oo, 0xA5, 8);
            std::memset(on, 0xA5, 8);
            reset_log();
            int ro = 0, rn = 0;
            std::size_t nout = 8;
            if (op == 0) {
                ro = o_al(&so);
                rn = d3priv::bits_alinhar_byte(&sn);
                nout = 0;
            } else if (op == 1) {
                std::uint64_t nb = rng.u() % 33;
                ro = o_ca0(&so, reinterpret_cast<std::uint32_t*>(oo), nb);
                rn = d3priv::bits_ler(&sn, reinterpret_cast<std::uint32_t*>(on), nb);
            } else if (op == 2) {
                std::uint64_t nb = (rng.u() % 5) * 8;
                ro = o_d40(&so, reinterpret_cast<std::uint32_t*>(oo), nb);
                rn = d3priv::bits_ler_bytes_be(&sn, reinterpret_cast<std::uint32_t*>(on), nb);
            } else {
                std::uint64_t nb = rng.u() % 65;
                ro = o_64(&so, reinterpret_cast<std::uint64_t*>(oo), nb);
                rn = d3priv::bits_ler64(&sn, reinterpret_cast<std::uint64_t*>(on), nb);
            }
            if (!cmp("seq", i, ro, rn, so, sn, oo, on, nout, g_orig_log)) quebrou = true;
        }
    }
}

}  // namespace

int main(int argc, char** argv) {
    const char* exe = nullptr;
    long N = 200000;
    std::uint64_t seed = 7;
    for (int i = 1; i < argc; i++) {
        if (std::strcmp(argv[i], "--seed") == 0 && i + 1 < argc)
            seed = std::strtoull(argv[++i], nullptr, 10);
        else if (!exe)
            exe = argv[i];
        else
            N = std::strtol(argv[i], nullptr, 10);
    }
    if (!exe) {
        std::fprintf(stderr, "uso: %s <exe> [N] [--seed S]\n", argv[0]);
        return 2;
    }
    if (!ar.carrega(exe)) {
        std::fprintf(stderr, "falha ao mapear %s em 0x140000000\n", exe);
        return 2;
    }
    g_vtbl = reinterpret_cast<const BitStreamVtbl*>(ar.at(kVtbl));
    run(N, seed);
    std::printf("TOTAL: %ld casos, %ld diferencas\n", g_casos, g_difs);
    return g_difs ? 1 : 0;
}
