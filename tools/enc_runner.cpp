// Validates the 14 bit encoders (Phase 2, batch 2d) against the exe originals.
//  (A) differential: same buffer (same address) and same stream for original and ours;
//      compares the whole buffer + guards, stream and return.
//  (B) round trip: writes and reads with the batch 1 decoders (original and ours).
//  (C) abort paths (overflow / out of range), in a fork, with shared memory.
// Usage: enc_runner <exe> [N] [--seed S] [--filhos F] [--half-exaustivo]
// Compile (from the root): g++ -std=c++20 -O2 -Iinclude tools/enc_runner.cpp src/portable/bits.cpp
#include "d3priv/bits.hpp"

#include <sys/mman.h>
#include <sys/wait.h>
#include <unistd.h>

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <map>
#include <random>
#include <string>
#include <vector>

using d3priv::BitStream;
using d3priv::BitStreamVtbl;
using d3priv::CampoDesc;

#define MS __attribute__((ms_abi))

namespace {

constexpr std::uint64_t kBase = 0x140000000ull;
constexpr std::uint64_t kVtblDec = 0x14105af38ull;
constexpr std::uint64_t kVtblEnc = 0x14105af50ull;
constexpr std::uint64_t kLogDec = 0x140170f40ull;
constexpr std::uint64_t kRegistro = 0x140171830ull;
constexpr std::uint64_t kAbort = 0x140176250ull;
constexpr std::size_t kGuarda = 16;
constexpr std::size_t kMax = 256;                 // useful bytes of the buffer
constexpr std::size_t kTot = kMax + 2 * kGuarda;  // with guards
constexpr int kSaidaAbort = 42;

int MS vazio_stub(void*, void*, void*, void*) { return 0; }
void MS abort_stub(int) { _exit(kSaidaAbort); }
void abort_nosso() { _exit(kSaidaAbort); }

struct Arena {
    char* base = nullptr;
    void* at(std::uint64_t va) const { return base + (va - kBase); }

    // movabs rax,imm64; jmp rax
    void desvia(std::uint64_t va, std::uint64_t alvo) {
        unsigned char* p = reinterpret_cast<unsigned char*>(at(va));
        p[0] = 0x48;
        p[1] = 0xB8;
        std::memcpy(p + 2, &alvo, 8);
        p[10] = 0xFF;
        p[11] = 0xE0;
    }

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
        desvia(kLogDec, reinterpret_cast<std::uint64_t>(&vazio_stub));
        desvia(kRegistro, reinterpret_cast<std::uint64_t>(&vazio_stub));
        desvia(kAbort, reinterpret_cast<std::uint64_t>(&abort_stub));
        return mprotect(base, r(op + 56), PROT_READ | PROT_EXEC) == 0;
    }
};

Arena ar;
const BitStreamVtbl* g_venc;
const BitStreamVtbl* g_vdec;

template <class Fn>
Fn orig(std::uint64_t va) {
    return reinterpret_cast<Fn>(ar.at(va));
}

struct Rng {
    std::mt19937_64 g;
    explicit Rng(std::uint64_t s) : g(s) {}
    std::uint64_t u() { return g(); }
    std::uint64_t ate(std::uint64_t n) { return g() % (n + 1); }  // 0..n
    void fill(void* b, std::size_t n) {
        auto* p = static_cast<std::uint8_t*>(b);
        for (std::size_t i = 0; i < n; i++) p[i] = static_cast<std::uint8_t>(g());
    }
    std::uint32_t floatbits() {
        static const std::uint32_t esp[] = {
            0,          0x80000000, 0x3f800000, 0xbf800000, 0x7f800000, 0xff800000,
            0x7fc00000, 0xffc00000, 0x7f800001, 1,          0x807fffff, 0x7f7fffff,
            0x34000000, 0x00800000, 0x477fff00, 0x38000000, 0x37ffffff, 0x38000001,
            0x47800000, 0x47ffffff, 0x48000000, 0xb8000000};
        return (g() & 1) ? esp[g() % (sizeof esp / 4)] : static_cast<std::uint32_t>(g());
    }
};

struct Conta {
    long casos = 0, difs = 0;
};
std::map<std::string, Conta> g_tab;
long g_difs_impressas = 0;

void registra(const std::string& nome, bool ok, const char* campo, long id) {
    Conta& c = g_tab[nome];
    ++c.casos;
    if (ok) return;
    ++c.difs;
    if (g_difs_impressas++ < 16) std::printf("  DIF %s [%s] caso=%ld\n", nome.c_str(), campo, id);
}

float f_de(std::uint32_t x) {
    float f;
    std::memcpy(&f, &x, 4);
    return f;
}
std::uint32_t bits_de(float f) {
    std::uint32_t x;
    std::memcpy(&x, &f, 4);
    return x;
}
std::uint64_t mascara(std::uint64_t n) { return n >= 64 ? ~0ull : (1ull << n) - 1; }

// ---------------- write operations ----------------

enum Op {
    DEF_POS,
    ALINHAR,
    G32,
    GRAVAR,
    BYTES_BE,
    STRING,
    BOOL,
    BLOB,
    G64,
    FECHAR,
    INTMM,
    FLOAT,
    N_OP
};
const char* const kNome[N_OP] = {
    "18a060 definir_pos",    "18a070 alinhar",        "18a0c0 gravar32",   "18a0d0 gravar",
    "18a170 gravar_bytes_be", "18a1e0 gravar_string", "18a2a0 gravar_bool", "18a2c0 gravar_blob",
    "18a380 gravar64",       "18a3f0 fechar_byte",    "188c20 int_minmax", "188a60 float"};

struct Args {
    Op op;
    std::uint64_t v = 0, n = 0;
    std::uint8_t bytes[40] = {};
    CampoDesc d;
};

// runs the operation on the stream; nossa=false calls the original. Returns the return value (0 if void).
int grava(bool nossa, const Args& a, BitStream* s) {
    const auto v32 = static_cast<std::uint32_t>(a.v);
    const auto i32 = static_cast<std::int32_t>(v32);
    const float fl = f_de(v32);
    switch (a.op) {
        case DEF_POS:
            nossa ? d3priv::bits_definir_pos(s, a.v)
                  : orig<void(MS*)(BitStream*, std::uint64_t)>(0x14018a060)(s, a.v);
            return 0;
        case ALINHAR:
            nossa ? d3priv::bits_alinhar_gravando(s) : orig<void(MS*)(BitStream*)>(0x14018a070)(s);
            return 0;
        case G32:
            nossa ? d3priv::bits_gravar32(s, v32)
                  : orig<void(MS*)(BitStream*, std::uint32_t)>(0x14018a0c0)(s, v32);
            return 0;
        case GRAVAR:
            nossa ? d3priv::bits_gravar(s, v32, a.n)
                  : orig<void(MS*)(BitStream*, std::uint32_t, std::uint64_t)>(0x14018a0d0)(s, v32,
                                                                                          a.n);
            return 0;
        case BYTES_BE:
            nossa ? d3priv::bits_gravar_bytes_be(s, v32, a.n)
                  : orig<void(MS*)(BitStream*, std::uint32_t, std::uint64_t)>(0x14018a170)(s, v32,
                                                                                          a.n);
            return 0;
        case STRING:
            nossa ? d3priv::bits_gravar_string(s, a.bytes, a.n)
                  : orig<void(MS*)(BitStream*, const std::uint8_t*, std::uint64_t)>(0x14018a1e0)(
                        s, a.bytes, a.n);
            return 0;
        case BOOL:
            nossa ? d3priv::bits_gravar_bool(s, v32)
                  : orig<void(MS*)(BitStream*, std::uint32_t)>(0x14018a2a0)(s, v32);
            return 0;
        case BLOB:
            nossa ? d3priv::bits_gravar_blob(s, a.bytes, a.n)
                  : orig<void(MS*)(BitStream*, const std::uint8_t*, std::uint64_t)>(0x14018a2c0)(
                        s, a.bytes, a.n);
            return 0;
        case G64:
            nossa ? d3priv::bits_gravar64(s, a.v, a.n)
                  : orig<void(MS*)(BitStream*, std::uint64_t, std::uint64_t)>(0x14018a380)(s, a.v,
                                                                                          a.n);
            return 0;
        case FECHAR:
            nossa ? d3priv::bits_fechar_byte(s) : orig<void(MS*)(BitStream*)>(0x14018a3f0)(s);
            return 0;
        case INTMM:
            return nossa ? d3priv::bits_gravar_int_minmax(&i32, &a.d, s)
                         : orig<int(MS*)(const std::int32_t*, const CampoDesc*, BitStream*)>(
                               0x140188c20)(&i32, &a.d, s);
        case FLOAT:
            return nossa ? d3priv::bits_gravar_float(&fl, &a.d, s)
                         : orig<int(MS*)(const float*, const CampoDesc*, BitStream*)>(0x140188a60)(
                               &fl, &a.d, s);
        default:
            std::abort();
    }
}

void desc_lixo(Rng& rng, CampoDesc& d) { rng.fill(&d, sizeof d); }

// int: min<=v<=max when 0x10 (weighted edges).
void gen_int(Rng& rng, Args& a) {
    desc_lixo(rng, a.d);
    a.d.bits = static_cast<std::int16_t>(rng.ate(32));
    auto mn = static_cast<std::int32_t>(rng.u()), mx = static_cast<std::int32_t>(rng.u());
    if ((rng.u() & 3) == 0) mn = INT32_MIN;
    if ((rng.u() & 3) == 0) mx = INT32_MAX;
    if (mn > mx) std::swap(mn, mx);
    a.d.min_i = mn;
    a.d.max_i = mx;
    std::int64_t v = mn + static_cast<std::int64_t>(rng.u() % (std::int64_t{mx} - mn + 1));
    if ((rng.u() & 3) == 0) v = (rng.u() & 1) ? mn : mx;
    if (!(a.d.flags & 0x10)) v = static_cast<std::int32_t>(rng.u());
    a.v = static_cast<std::uint32_t>(v);
}

bool na_faixa(float v, float mn, float mx) { return (v >= mn) && !(v > mx); }

// float: with 0x10, v respects the original's predicate (weighted edges).
void gen_float(Rng& rng, Args& a, int bits) {
    desc_lixo(rng, a.d);
    a.d.bits = static_cast<std::int16_t>(bits);
    a.d.flags = static_cast<unsigned char>(rng.u());  // 0x10/0x80 and garbage in the others
    for (;;) {
        std::uint32_t mn = rng.floatbits(), mx = rng.floatbits(), v = rng.floatbits();
        if (f_de(mn) > f_de(mx)) std::swap(mn, mx);
        switch (rng.u() % 5) {
            case 0: v = mn; break;
            case 1: v = mx; break;
            case 2: {
                float t = static_cast<float>(rng.u() % 1000001) / 1000000.0f;
                v = bits_de(f_de(mn) + t * (f_de(mx) - f_de(mn)));
                break;
            }
            default: break;
        }
        if ((a.d.flags & 0x10) && !na_faixa(f_de(v), f_de(mn), f_de(mx))) continue;
        std::memcpy(&a.d.min_i, &mn, 4);
        std::memcpy(&a.d.max_i, &mx, 4);
        a.v = v;
        return;
    }
}

// how many bits the operation writes from pos (to fit within the limit).
std::uint64_t custo(const Args& a, std::uint64_t pos) {
    const std::uint64_t al = (8 - (pos & 7)) & 7;
    switch (a.op) {
        case DEF_POS: return 0;
        case ALINHAR:
        case FECHAR: return al;
        case G32: return 32;
        case GRAVAR:
        case BYTES_BE:
        case G64: return a.n;
        case STRING:
        case BLOB: return al + 8 * a.n;
        case BOOL: return 1;
        case INTMM: return static_cast<std::uint64_t>(a.d.bits);
        case FLOAT: return std::max<std::uint64_t>(32, static_cast<std::uint64_t>(a.d.bits));
        default: return 0;
    }
}

void gen(Rng& rng, Op op, Args& a) {
    a.op = op;
    a.v = rng.u();
    a.n = 0;
    rng.fill(a.bytes, sizeof a.bytes);
    for (auto& b : a.bytes)
        if ((rng.u() & 7) == 0) b = 0;
    switch (op) {
        case DEF_POS:
            if (rng.u() & 1) a.v = rng.ate(kMax * 8);
            break;
        case GRAVAR: a.n = rng.ate(32); break;
        case BYTES_BE: a.n = rng.ate(4) * 8; break;
        case STRING:
        case BLOB: a.n = rng.ate(32); break;
        case BOOL:
            if ((rng.u() & 3) == 0) a.v = 0;
            break;
        case G64: a.n = rng.ate(64); break;
        case INTMM: gen_int(rng, a); break;
        case FLOAT: gen_float(rng, a, static_cast<int>(rng.ate(32))); break;
        default: break;
    }
}

// ---------------- (A) differential ----------------

std::uint8_t* g_tot;  // buffer with guards (shared memory)
std::uint8_t* g_buf;  // = g_tot + kGuarda

void inicia(BitStream& s, const BitStreamVtbl* vt, std::size_t n, std::uint64_t pos) {
    s.vtbl = vt;
    d3priv::bits_iniciar(&s, g_buf, n);
    s.pos_bits = pos;
}

void lixo_inicial(Rng& rng) {
    if (rng.u() & 1)
        std::memset(g_tot, 0, kTot);
    else
        rng.fill(g_tot, kTot);
}

bool mesmo_stream(const BitStream& a, const BitStream& b) {
    return a.vtbl == b.vtbl && a.dados == b.dados && a.limite_bits == b.limite_bits &&
           a.pos_bits == b.pos_bits;
}

// applies the operation on both sides from the current state of g_tot/stream.
bool passo(const std::string& nome, long id, const Args& a, BitStream& s) {
    std::uint8_t antes[kTot], depois_o[kTot];
    std::memcpy(antes, g_tot, kTot);
    BitStream so = s;
    const int ro = grava(false, a, &so);
    std::memcpy(depois_o, g_tot, kTot);
    std::memcpy(g_tot, antes, kTot);
    BitStream sn = s;
    const int rn = grava(true, a, &sn);
    const char* campo = nullptr;
    if (ro != rn)
        campo = "ret";
    else if (!mesmo_stream(so, sn))
        campo = "stream";
    else if (std::memcmp(depois_o, g_tot, kTot) != 0)
        campo = "bytes";
    registra(nome, !campo, campo ? campo : "", id);
    s = sn;
    return !campo;
}

// picks limit and pos so that the operation fits (or int/float returns 0).
void posiciona(Rng& rng, const Args& a, std::size_t& n, std::uint64_t& pos) {
    for (;;) {
        n = rng.ate(kMax);
        const std::uint64_t lim = n * 8;
        pos = rng.ate(lim);
        if ((rng.u() & 7) == 0) pos = lim - std::min<std::uint64_t>(lim, rng.ate(72));
        if (pos + custo(a, pos) <= lim) return;
        // BE bytes only checks the limit at the start of each byte: unaligned, the last one goes
        // past `lim` in pos without aborting (the written byte is still inside the buffer).
        if (a.op == BYTES_BE && a.n && pos + a.n - 8 < lim) return;
        // no space in int/float: return 0, no effect (safe in the main process)
        if ((a.op == INTMM || a.op == FLOAT) &&
            pos + static_cast<std::uint64_t>(a.d.bits) > lim)
            return;
    }
}

void diferencial(Rng& rng, long N) {
    for (int op = 0; op < N_OP; op++) {
        for (long i = 0; i < N; i++) {
            Args a;
            gen(rng, static_cast<Op>(op), a);
            std::size_t n;
            std::uint64_t pos;
            posiciona(rng, a, n, pos);
            // BE bytes: half aligned, half unaligned (extra pass)
            if (a.op == BYTES_BE && (rng.u() & 1)) {
                pos &= ~7ull;
                if (pos + a.n > n * 8) pos = 0, n = kMax;
            }
            lixo_inicial(rng);
            BitStream s;
            inicia(s, g_venc, n, pos);
            passo(std::string("A ") + kNome[op], i, a, s);
        }
    }
    // write with n in 33..64 (the offset wraps around)
    for (long i = 0; i < N; i++) {
        Args a;
        gen(rng, GRAVAR, a);
        a.n = 33 + rng.ate(31);
        lixo_inicial(rng);
        BitStream s;
        inicia(s, g_venc, kMax, rng.ate(kMax * 8 - 64));
        passo("A 18a0d0 gravar n=33..64", i, a, s);
    }
    // sequences of 1..16 operations on the same stream
    for (long i = 0; i < N; i++) {
        lixo_inicial(rng);
        BitStream s;
        inicia(s, g_venc, kMax, rng.ate(64));
        const int ops = 1 + static_cast<int>(rng.ate(15));
        for (int k = 0; k < ops; k++) {
            Args a;
            gen(rng, static_cast<Op>(rng.u() % N_OP), a);
            if (a.op == DEF_POS) a.v = rng.ate(kMax * 4);
            if (s.pos_bits + custo(a, s.pos_bits) > s.limite_bits) break;
            if (!passo("A sequencias (passos)", i, a, s)) break;
        }
    }
}

// float_para_half: return (pointer) and value.
bool half_um(std::uint32_t x) {
    using F = std::uint16_t*(MS*)(std::uint16_t*, float);
    std::uint16_t ho = 0xa5a5, hn = 0xa5a5;
    std::uint16_t* ro = orig<F>(0x140189b70)(&ho, f_de(x));
    std::uint16_t* rn = d3priv::float_para_half(&hn, f_de(x));
    return ro == &ho && rn == &hn && ho == hn;
}

void half_testes(Rng& rng, long N, bool exaustivo) {
    for (long i = 0; i < N; i++) registra("A 189b70 float_para_half", half_um(rng.floatbits()), "h", i);
    for (std::uint32_t h = 0; h < 0x10000; h++) {
        std::uint16_t hv = static_cast<std::uint16_t>(h), volta = 0;
        const float f = d3priv::half_para_float(&hv);
        d3priv::float_para_half(&volta, f);
        registra("B 189b70 half->float->half (65536)", volta == hv && half_um(bits_de(f)), "id", h);
    }
    if (exaustivo) {
        long difs = 0;
        std::uint32_t x = 0;
        do {
            if (!half_um(x)) ++difs;
        } while (++x != 0);
        Conta& c = g_tab["A 189b70 exaustivo 2^32"];
        c.casos = 1L << 32;
        c.difs = difs;
    }
}

// ---------------- (B) round trip ----------------

struct Lido {
    int ret = 0;
    std::uint64_t u = 0;
    char b[48] = {};
};

Lido le(bool nossa, const Args& a, BitStream* s) {
    Lido r;
    std::memset(r.b, 0x5A, sizeof r.b);
    std::uint32_t t = 0;
    std::int32_t i = 0;
    std::uint64_t q = 0;
    float f = 0;
    auto ca0 = [&](std::uint64_t n) {
        return nossa ? d3priv::bits_ler(s, &t, n)
                     : orig<int(MS*)(BitStream*, std::uint32_t*, std::uint64_t)>(0x140189ca0)(s, &t,
                                                                                             n);
    };
    auto alinha = [&] {
        return nossa ? d3priv::bits_alinhar_byte(s)
                     : orig<int(MS*)(BitStream*)>(0x140189c80)(s);
    };
    switch (a.op) {
        case DEF_POS:
        case G32: r.ret = ca0(32); r.u = t; break;
        case GRAVAR: r.ret = ca0(a.n); r.u = t; break;
        case ALINHAR: r.ret = alinha(); break;
        case FECHAR: {  // reads the padding (must be zero) without going past the byte
            r.ret = ca0((8 - (s->pos_bits & 7)) & 7);
            r.u = t;
            break;
        }
        case BYTES_BE:
            r.ret = nossa ? d3priv::bits_ler_bytes_be(s, &t, a.n)
                          : orig<int(MS*)(BitStream*, std::uint32_t*, std::uint64_t)>(0x140189d40)(
                                s, &t, a.n);
            r.u = t;
            break;
        case BOOL:
            r.ret = nossa ? d3priv::bits_ler_bool(s, &i)
                          : orig<int(MS*)(BitStream*, std::int32_t*)>(0x140189ea0)(s, &i);
            r.u = static_cast<std::uint32_t>(i);
            break;
        case G64:
            r.ret = nossa ? d3priv::bits_ler64(s, &q, a.n)
                          : orig<int(MS*)(BitStream*, std::uint64_t*, std::uint64_t)>(0x140189fa0)(
                                s, &q, a.n);
            r.u = q;
            break;
        case BLOB:
            r.ret = nossa ? d3priv::bits_ler_blob(s, reinterpret_cast<std::uint8_t*>(r.b), a.n)
                          : orig<int(MS*)(BitStream*, char*, std::uint64_t)>(0x140189ed0)(s, r.b,
                                                                                         a.n);
            break;
        case STRING:
            r.ret = nossa ? d3priv::bits_ler_string(s, r.b, a.n)
                          : orig<int(MS*)(BitStream*, char*, std::uint64_t)>(0x140189db0)(s, r.b,
                                                                                         a.n);
            break;
        case INTMM:
            r.ret = nossa ? d3priv::bits_ler_int_minmax(&i, &a.d, s)
                          : orig<int(MS*)(std::int32_t*, const CampoDesc*, BitStream*)>(
                                0x140188b80)(&i, &a.d, s);
            r.u = static_cast<std::uint32_t>(i);
            break;
        case FLOAT:
            r.ret = nossa ? d3priv::bits_ler_float(&f, &a.d, s)
                          : orig<int(MS*)(float*, const CampoDesc*, BitStream*)>(0x1401889a0)(
                                &f, &a.d, s);
            r.u = bits_de(f);
            break;
        default: std::abort();
    }
    return r;
}

// generates a case with a defined round trip (domain of l2-enc.md).
void gen_volta(Rng& rng, Op op, Args& a, std::uint64_t& pos) {
    gen(rng, op, a);
    switch (op) {
        case BYTES_BE: pos &= ~7ull; break;
        case STRING:
            for (auto& b : a.bytes)
                if (b == 0) b = 1;
            break;
        case INTMM: {
            if (a.d.flags & 0x10) {  // (max-min) fits in d.bits
                const std::uint32_t amp =
                    static_cast<std::uint32_t>(rng.u() & mascara(a.d.bits));
                const std::int64_t mn =
                    INT32_MIN + static_cast<std::int64_t>(rng.u() % ((1ull << 32) - amp));
                a.d.min_i = static_cast<std::int32_t>(mn);
                a.d.max_i = static_cast<std::int32_t>(mn + amp);
                std::uint32_t off = static_cast<std::uint32_t>(rng.u() % (std::uint64_t{amp} + 1));
                if ((rng.u() & 3) == 0) off = (rng.u() & 1) ? amp : 0;
                a.v = static_cast<std::uint32_t>(mn + off);
            } else {
                a.v &= mascara(a.d.bits);
            }
            break;
        }
        case FLOAT: gen_float(rng, a, 32); break;
        default: break;
    }
}

// value the decoder must return.
bool confere(const Args& a, const Lido& r) {
    switch (a.op) {
        case DEF_POS:
        case G32: return r.ret == 0 && r.u == static_cast<std::uint32_t>(a.v);
        case GRAVAR:
        case BYTES_BE:
        case G64: return r.ret == 0 && r.u == (a.v & mascara(a.n));
        case ALINHAR: return r.ret == 0;
        case FECHAR: return r.ret == 0 && r.u == 0;
        case BOOL: return r.ret == 0 && r.u == (static_cast<std::uint32_t>(a.v) != 0);
        case BLOB: return r.ret == 0 && std::memcmp(r.b, a.bytes, a.n) == 0 && r.b[a.n] == 0x5A;
        case STRING: return r.ret == 0 && std::memcmp(r.b, a.bytes, a.n) == 0 && r.b[a.n] == 0;
        case INTMM: return r.ret == 0 && r.u == static_cast<std::uint32_t>(a.v);
        case FLOAT: {
            const auto v = static_cast<std::uint32_t>(a.v);
            if (!(a.d.flags & 0x80)) return r.ret == 0 && r.u == v;
            std::uint16_t h;
            d3priv::float_para_half(&h, f_de(v));
            const float t = d3priv::half_para_float(&h);
            // the decoder tests the range on the truncated value
            if ((a.d.flags & 0x10) && !na_faixa(t, a.d.min_f(), a.d.max_f()))
                return r.ret == 2 && r.u == 0;
            return r.ret == 0 && r.u == bits_de(t);
        }
        default: return false;
    }
}

// writes the program (with whom = gw), closes the byte, reads with each decoder.
void programa(const std::string& nome, long id, std::vector<Args>& prog, std::uint64_t ini) {
    for (int gw = 0; gw < 2; gw++) {
        BitStream s;
        inicia(s, g_venc, kMax, ini);
        std::vector<std::uint64_t> antes, depois;
        for (const Args& a : prog) {
            if (a.op == DEF_POS) {  // def_pos: jumps to a.n and writes 32 bits there
                grava(gw, Args{DEF_POS, a.n, 0, {}, {}}, &s);
                antes.push_back(s.pos_bits);
                grava(gw, Args{G32, a.v, 0, {}, {}}, &s);
            } else {
                antes.push_back(s.pos_bits);
                const int ret = grava(gw, a, &s);
                if ((a.op == INTMM || a.op == FLOAT) && ret != 1) {
                    registra(nome, false, "ret-grava", id);
                    return;
                }
            }
            depois.push_back(s.pos_bits);
        }
        grava(gw, Args{FECHAR, 0, 0, {}, {}}, &s);
        for (int rd = 0; rd < 2; rd++) {
            BitStream r = s;
            r.vtbl = g_vdec;
            const char* campo = nullptr;
            for (std::size_t k = 0; k < prog.size() && !campo; k++) {
                r.pos_bits = prog[k].op == DEF_POS ? antes[k] : (k ? depois[k - 1] : ini);
                const Lido l = le(rd, prog[k], &r);
                if (!confere(prog[k], l))
                    campo = "valor";
                else if (prog[k].op != FECHAR && r.pos_bits != depois[k])
                    campo = "pos";  // fechar_byte does not advance; the rest advances the same
                else if (prog[k].op == FECHAR && r.vtbl != g_vdec)
                    campo = "stream";
            }
            if (campo) {
                registra(nome, false, campo, id);
                return;
            }
        }
    }
    registra(nome, true, "", id);
}

void ida_e_volta(Rng& rng, long N) {
    static const Op ops[] = {DEF_POS, ALINHAR, G32,  GRAVAR, BYTES_BE, STRING,
                             BOOL,    BLOB,    G64,  FECHAR, INTMM,    FLOAT};
    for (Op op : ops) {
        for (long i = 0; i < N; i++) {
            std::uint64_t pos = rng.ate(512);
            Args a;
            gen_volta(rng, op, a, pos);
            if (op == DEF_POS) a.n = rng.ate(kMax * 8 - 32);
            lixo_inicial(rng);
            std::vector<Args> p{a};
            programa(std::string("B ") + kNome[op], i, p, pos);
        }
    }
    for (long i = 0; i < N; i++) {  // programs of 1..16 operations
        lixo_inicial(rng);
        const std::uint64_t ini = rng.ate(64);
        std::uint64_t pos = ini;
        std::vector<Args> p;
        const int n = 1 + static_cast<int>(rng.ate(15));
        for (int k = 0; k < n; k++) {
            // without DEF_POS/FECHAR: they do not compose a sequential stream
            const Op op = ops[1 + rng.u() % 11];
            if (op == FECHAR) continue;
            std::uint64_t q = pos;
            Args a;
            gen_volta(rng, op, a, q);
            if (op == BYTES_BE && (pos & 7)) continue;
            if (pos + custo(a, pos) > kMax * 8) break;
            pos += custo(a, pos);
            p.push_back(a);
        }
        programa("B sequencias", i, p, ini);
    }
}

// ---------------- (C) abort, in a fork ----------------

struct Comp {
    BitStream s;
    std::uint8_t tot[kTot];
};
Comp* g_comp;  // MAP_SHARED: survives the child's _exit

int roda_filho(bool nossa, const Args& a, std::size_t n, std::uint64_t pos,
               const std::uint8_t* ini) {
    std::memcpy(g_comp->tot, ini, kTot);
    g_comp->s.vtbl = g_venc;
    d3priv::bits_iniciar(&g_comp->s, g_comp->tot + kGuarda, n);
    g_comp->s.pos_bits = pos;
    const pid_t p = fork();
    if (p < 0) std::abort();
    if (p == 0) {
        grava(nossa, a, &g_comp->s);
        _exit(0);
    }
    int st = 0;
    waitpid(p, &st, 0);
    return WIFEXITED(st) ? WEXITSTATUS(st) : 1000 + WTERMSIG(st);
}

void filho_caso(const std::string& nome, long id, Rng& rng, const Args& a, std::size_t n,
                std::uint64_t pos) {
    std::uint8_t ini[kTot], fim_o[kTot];
    rng.fill(ini, kTot);
    const int eo = roda_filho(false, a, n, pos, ini);
    const BitStream so = g_comp->s;
    std::memcpy(fim_o, g_comp->tot, kTot);
    const int en = roda_filho(true, a, n, pos, ini);
    const char* campo = nullptr;
    if (eo != kSaidaAbort || en != kSaidaAbort)
        campo = "saida";
    else if (!mesmo_stream(so, g_comp->s))
        campo = "stream";
    else if (std::memcmp(fim_o, g_comp->tot, kTot) != 0)
        campo = "bytes";
    registra(nome, !campo, campo ? campo : "", id);
}

void aborts(Rng& rng, long F) {
    // buffer overflow in the primitives that write
    static const Op ops[] = {ALINHAR, G32, GRAVAR, BYTES_BE, STRING, BOOL, BLOB, G64, FECHAR};
    for (Op op : ops) {
        for (long i = 0; i < F; i++) {
            Args a;
            std::size_t n;
            std::uint64_t pos, lim;
            do {
                gen(rng, op, a);
                n = rng.ate(64);
                lim = n * 8;
                pos = lim - std::min<std::uint64_t>(lim, rng.ate(40));
                if (op == ALINHAR || op == FECHAR) pos = lim + 1 + rng.ate(20);
                if (op == BYTES_BE) pos &= ~7ull;  // unaligned may finish without aborting
            } while (!(op == ALINHAR || op == FECHAR ? (pos & 7) != 0
                                                     : pos + custo(a, pos) > lim));
            // aligning with pos >= limit and unaligned: overflows
            filho_caso(std::string("C estouro ") + kNome[op], i, rng, a, n, pos);
        }
    }
    for (long i = 0; i < F; i++) {  // BE bytes with n not a multiple of 8
        Args a;
        gen(rng, BYTES_BE, a);
        a.n = rng.ate(32) * 8 + 1 + rng.ate(6);
        filho_caso("C 18a170 n nao multiplo de 8", i, rng, a, rng.ate(64), 0);
    }
    for (long i = 0; i < F; i++) {  // int out of range
        Args a;
        gen_int(rng, a);
        a.op = INTMM;
        a.d.flags |= 0x10;
        do {
            a.d.min_i = static_cast<std::int32_t>(rng.u());
            a.d.max_i = static_cast<std::int32_t>(rng.u());
            a.v = static_cast<std::uint32_t>(rng.u());
            if (rng.u() & 1)  // just past the edge
                a.v = (rng.u() & 1) ? static_cast<std::uint32_t>(a.d.min_i) - 1
                                    : static_cast<std::uint32_t>(a.d.max_i) + 1;
        } while (static_cast<std::int32_t>(a.v) >= a.d.min_i &&
                 static_cast<std::int32_t>(a.v) <= a.d.max_i);
        filho_caso("C 188c20 fora da faixa", i, rng, a, 64, rng.ate(256));
    }
    for (long i = 0; i < F; i++) {  // float out of range
        Args a;
        gen_float(rng, a, 32);
        a.op = FLOAT;
        a.d.flags |= 0x10;
        std::uint32_t mn, mx, v;
        do {
            mn = rng.floatbits();
            mx = rng.floatbits();
            v = rng.floatbits();
        } while (na_faixa(f_de(v), f_de(mn), f_de(mx)));
        std::memcpy(&a.d.min_i, &mn, 4);
        std::memcpy(&a.d.max_i, &mx, 4);
        a.v = v;
        filho_caso("C 188a60 fora da faixa", i, rng, a, 64, rng.ate(256));
    }
    for (long i = 0; i < F; i++) {  // float with bits < 32 at the end of the buffer: overflows
        Args a;
        gen_float(rng, a, static_cast<int>(rng.ate(31)));
        a.op = FLOAT;
        const std::size_t n = 4 + rng.ate(60);
        const std::uint64_t lim = n * 8;
        const std::uint64_t bits = static_cast<std::uint64_t>(a.d.bits);
        const std::uint64_t pos = lim - bits - rng.ate(31 - bits);
        filho_caso("C 188a60 bits<32 no fim", i, rng, a, n, pos);
    }
}

}  // namespace

int main(int argc, char** argv) {
    const char* exe = nullptr;
    long N = 200000, F = 2000;
    std::uint64_t seed = 7;
    bool exaustivo = false;
    for (int i = 1; i < argc; i++) {
        if (std::strcmp(argv[i], "--seed") == 0 && i + 1 < argc)
            seed = std::strtoull(argv[++i], nullptr, 10);
        else if (std::strcmp(argv[i], "--filhos") == 0 && i + 1 < argc)
            F = std::strtol(argv[++i], nullptr, 10);
        else if (std::strcmp(argv[i], "--half-exaustivo") == 0)
            exaustivo = true;
        else if (!exe)
            exe = argv[i];
        else
            N = std::strtol(argv[i], nullptr, 10);
    }
    if (!exe) {
        std::fprintf(stderr, "uso: %s <exe> [N] [--seed S] [--filhos F] [--half-exaustivo]\n",
                     argv[0]);
        return 2;
    }
    if (!ar.carrega(exe)) {
        std::fprintf(stderr, "falha ao mapear %s em 0x140000000\n", exe);
        return 2;
    }
    g_venc = reinterpret_cast<const BitStreamVtbl*>(ar.at(kVtblEnc));
    g_vdec = reinterpret_cast<const BitStreamVtbl*>(ar.at(kVtblDec));
    d3priv::g_bits_abort = &abort_nosso;
    void* m = mmap(nullptr, sizeof(Comp), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    if (m == MAP_FAILED) return 2;
    g_comp = static_cast<Comp*>(m);
    static std::uint8_t tot[kTot];
    g_tot = tot;
    g_buf = tot + kGuarda;

    Rng rng(seed);
    diferencial(rng, N);
    half_testes(rng, N, exaustivo);
    ida_e_volta(rng, N);
    aborts(rng, F);

    long casos = 0, difs = 0;
    for (const auto& [nome, c] : g_tab) {
        std::printf("%-40s %12ld casos %ld difs\n", nome.c_str(), c.casos, c.difs);
        casos += c.casos;
        difs += c.difs;
    }
    std::printf("TOTAL (seed %llu): %ld casos, %ld diferencas\n", (unsigned long long)seed, casos,
                difs);
    return difs ? 1 : 0;
}
