// Phase 2 L2g: validates the 8 AttributeCompressor methods, the dispatch (attr_ler /
// attr_gravar, with the REAL table built by 0x1400907f0), the accessor and attr_chave.
//  A: differential (return, stream, buffer+guards, AttrVal, log)
//  B: round trip (writes original/ours x reads original/ours)
//  C: out of range in write (assert), in a fork
// Usage: attr_runner <exe> [N] [--seed S] [--filhos F]. Linux x86-64 only.
// Compile (from the root): g++ -std=c++20 -O2 -Iinclude tools/attr_runner.cpp src/portable/bits.cpp src/portable/attr.cpp
#include "d3priv/attr.hpp"

#include <asm/prctl.h>
#include <sys/mman.h>
#include <sys/syscall.h>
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
#include <set>
#include <string>
#include <vector>

using d3priv::AttrCompressor;
using d3priv::AttrVal;
using d3priv::BitStream;
using d3priv::BitStreamVtbl;

#define MS __attribute__((ms_abi))

namespace {

constexpr std::uint64_t kBase = 0x140000000ull;
constexpr std::uint64_t kVtblDec = 0x14105af38ull, kVtblEnc = 0x14105af50ull;
constexpr std::uint64_t kTabela = 0x14176ac30ull, kInitTabela = 0x1400907f0ull;
constexpr std::uint32_t kIds = 0x5cd;
constexpr int kSaidaAbort = 42;

char* g_img = nullptr;
std::size_t g_img_tam = 0;
char* at(std::uint64_t va) { return g_img + (va - kBase); }
template <class Fn>
Fn orig(std::uint64_t va) {
    return reinterpret_cast<Fn>(at(va));
}

std::uint64_t g_orig_log = 0;
long g_allocs = 0;
int MS log_stub(void*, void*, void*, void*) {
    ++g_orig_log;
    return 0;
}
int MS vazio_stub(void*, void*, void*, void*) { return 0; }
void MS abort_stub(int) { _exit(kSaidaAbort); }
void abort_nosso() { _exit(kSaidaAbort); }
int MS atexit_stub(void*) { return 0; }
void* MS alloc_stub(std::size_t n) {
    ++g_allocs;
    return std::calloc(1, n);
}

void desvia(std::uint64_t va, const void* alvo) {
    unsigned char* p = reinterpret_cast<unsigned char*>(at(va));
    std::uint64_t a = reinterpret_cast<std::uint64_t>(alvo);
    p[0] = 0x48;
    p[1] = 0xB8;
    std::memcpy(p + 2, &a, 8);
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
    g_img_tam = r(op + 56);
    void* m = mmap(reinterpret_cast<void*>(kBase), g_img_tam, PROT_READ | PROT_WRITE | PROT_EXEC,
                   MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
    if (m != reinterpret_cast<void*>(kBase)) return false;
    g_img = static_cast<char*>(m);
    for (int i = 0; i < ns; i++) {
        const std::size_t s = op + so + 40 * i;
        std::memcpy(g_img + r(s + 12), &d[r(s + 20)], std::min(r(s + 8), r(s + 16)));
    }
    desvia(0x140170f40, reinterpret_cast<void*>(&log_stub));
    desvia(0x140171830, reinterpret_cast<void*>(&vazio_stub));
    desvia(0x140176250, reinterpret_cast<void*>(&abort_stub));
    desvia(0x140175460, reinterpret_cast<void*>(&alloc_stub));
    desvia(0x140c71174, reinterpret_cast<void*>(&atexit_stub));
    return true;
}

// fake TEB, as in desc_runner (the initializer may touch gs:)
bool teb_falso() {
    static std::uint64_t teb[512], vetor[64];
    static unsigned char bloco[1 << 16];
    std::int32_t epoca = INT32_MIN;
    std::memcpy(bloco + 0x60, &epoca, 4);
    for (auto& v : vetor) v = reinterpret_cast<std::uint64_t>(bloco);
    teb[0x58 / 8] = reinterpret_cast<std::uint64_t>(vetor);
    teb[0x30 / 8] = reinterpret_cast<std::uint64_t>(teb);
    return syscall(SYS_arch_prctl, ARCH_SET_GS, teb) == 0;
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
            0x34000000, 0x00800000, 0x477fff00, 0x477fffff, 0x47800000, 0x47800001,
            0xc77fffff, 0xc7800000, 0xc7800001, 0x38000000, 0x37ffffff, 0x38000001};
        switch (g() % 4) {
            case 0: return esp[g() % (sizeof esp / 4)];
            case 1: {  // usual game range, around the threshold
                const float f = static_cast<float>(static_cast<std::int64_t>(g() % 280001) - 140000) *
                                ((g() & 1) ? 1.0f : 0.001f);
                std::uint32_t x;
                std::memcpy(&x, &f, 4);
                return x;
            }
            default: return static_cast<std::uint32_t>(g());
        }
    }
};

// ---------------------------------------------------------------- methods
using FnLer = int(MS*)(const AttrCompressor*, BitStream*, AttrVal*);
using FnGravar = int(MS*)(const AttrCompressor*, BitStream*, const AttrVal*);

template <auto F, class V>
int MS thunk(const AttrCompressor* c, BitStream* s, V* v) {
    return F(c, s, v);
}

struct Classe {
    const char* nome;
    std::uint64_t vtbl, va_ler, va_gravar;
    int tipo;
    FnLer ler;
    FnGravar gravar;
};

const Classe kClasses[4] = {
    {"uncompressed", 0x1410df4c0, 0x1408c0510, 0x1408c06c0, 0,
     &thunk<d3priv::attr_uncompressed_ler, AttrVal>,
     &thunk<d3priv::attr_uncompressed_gravar, const AttrVal>},
    {"boundedint", 0x1410df4e0, 0x1408c03a0, 0x1408c0530, 1,
     &thunk<d3priv::attr_boundedint_ler, AttrVal>,
     &thunk<d3priv::attr_boundedint_gravar, const AttrVal>},
    {"float16", 0x1410df500, 0x1408c0430, 0x1408c05a0, 3,
     &thunk<d3priv::attr_float16_ler, AttrVal>,
     &thunk<d3priv::attr_float16_gravar, const AttrVal>},
    {"floatvar", 0x1410df520, 0x1408c0480, 0x1408c0600, 4,
     &thunk<d3priv::attr_floatvar_ler, AttrVal>,
     &thunk<d3priv::attr_floatvar_gravar, const AttrVal>},
};

const Classe& classe_de(int tipo) {
    for (const Classe& c : kClasses)
        if (c.tipo == tipo) return c;
    std::fprintf(stderr, "tipo de compressor inesperado: %d\n", tipo);
    std::exit(2);
}

// vtable slots: original or ours (the dispatch calls through the vtable)
void troca_slots(bool nosso) {
    for (const Classe& c : kClasses) {
        std::uint64_t* v = reinterpret_cast<std::uint64_t*>(at(c.vtbl));
        v[1] = nosso ? reinterpret_cast<std::uint64_t>(c.gravar)
                     : reinterpret_cast<std::uint64_t>(at(c.va_gravar));
        v[2] = nosso ? reinterpret_cast<std::uint64_t>(c.ler) : reinterpret_cast<std::uint64_t>(at(c.va_ler));
    }
}

// (min,max) of BoundedInt surveyed in l2f.md
const std::int32_t kPares[35][2] = {
    {-4095, 16383}, {-1, 2},    {-1, 3},   {-1, 6},   {-1, 7},   {-1, 8},     {-1, 9},
    {-1, 11},       {-1, 23},   {-1, 28},  {-1, 30},  {-1, 31},  {-1, 70},    {-1, 77},
    {-1, 99},       {-1, 100},  {-1, 20000}, {-1, 16777214}, {0, 1}, {0, 2},  {0, 3},
    {0, 4},         {0, 5},     {0, 14},   {0, 15},   {0, 31},   {0, 32},     {0, 70},
    {0, 99},        {0, 128},   {0, 255},  {0, 511},  {0, 910},  {0, 4095},   {0, 16777215}};

std::uint32_t bits_da_faixa(std::uint32_t faixa) {  // 0x14017d940 + 1
    std::uint32_t n = 0;
    for (; faixa > 1; faixa >>= 1) ++n;
    return n + 1;
}

// volta = true: coherent parameters (round trip defined)
AttrCompressor sintetiza(Rng& rng, const Classe& k, bool volta) {
    AttrCompressor c;
    rng.fill(&c, sizeof c);
    c.vtbl = reinterpret_cast<void* const*>(at(k.vtbl));
    c.tipo = k.tipo;
    c.prox = nullptr;
    if (k.tipo == 0) {
        c.p18 = (volta || rng.u() % 4) ? 32 : static_cast<std::int32_t>(rng.ate(32));
    } else if (k.tipo == 3) {
        c.p18 = (volta || rng.u() % 4) ? 16 : static_cast<std::int32_t>(rng.ate(32));
    } else if (k.tipo == 1) {
        const std::uint64_t m = rng.ate(9);
        if (m < 6) {
            const auto& p = kPares[rng.ate(34)];
            c.p18 = p[0];
            c.p1c = p[1];
        } else {
            std::int32_t a = static_cast<std::int32_t>(rng.u()), b = static_cast<std::int32_t>(rng.u());
            if (m == 6) a = INT32_MIN, b = INT32_MAX;
            if (m == 7) b = a;  // range 0
            if (m == 8) b = a == INT32_MAX ? a : a + 1;  // range 1
            c.p18 = std::min(a, b);
            c.p1c = std::max(a, b);
        }
        c.p20 = bits_da_faixa(static_cast<std::uint32_t>(c.p1c) - static_cast<std::uint32_t>(c.p18));
        // differential: bits incoherent with the range (includes bounds that reject)
        if (!volta && rng.u() % 8 == 0) c.p20 = static_cast<std::uint32_t>(rng.ate(32));
    }
    return c;
}

std::int32_t na_faixa(Rng& rng, const AttrCompressor& c) {
    const std::uint32_t amp = static_cast<std::uint32_t>(c.p1c) - static_cast<std::uint32_t>(c.p18);
    std::uint32_t off = static_cast<std::uint32_t>(rng.u() % (std::uint64_t{amp} + 1));
    if (rng.u() % 4 == 0) off = (rng.u() & 1) ? amp : 0;
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(c.p18) + off);
}

AttrVal valor(Rng& rng, const AttrCompressor& c) {
    AttrVal v;
    rng.fill(&v, sizeof v);
    if (c.tipo == 1) v.val.i = na_faixa(rng, c);
    else if (c.tipo >= 3) v.val.u = rng.floatbits();
    return v;
}

// ---------------------------------------------------------------- scoreboard
struct Conta {
    long casos = 0, difs = 0, ret0 = 0, ret1 = 0, ret2 = 0;
};
std::map<std::string, Conta> g_tab;
long g_impressas = 0;
std::uint64_t g_logs = 0;

void registra(const std::string& nome, const char* dif, long id, int ret = -1) {
    Conta& c = g_tab[nome];
    ++c.casos;
    if (ret == 0) ++c.ret0;
    if (ret == 1) ++c.ret1;
    if (ret == 2) ++c.ret2;
    if (!dif) return;
    ++c.difs;
    if (g_impressas++ < 16) std::printf("  DIF %s [%s] caso=%ld\n", nome.c_str(), dif, id);
}

constexpr std::size_t kGuarda = 16, kMax = 64, kTot = kMax + 2 * kGuarda;
std::uint8_t g_tot[kTot];

void lixo(Rng& rng) {
    if (rng.u() & 1) std::memset(g_tot, 0, kTot);
    else rng.fill(g_tot, kTot);
}

BitStream stream(std::uint64_t vtbl, std::size_t n, std::uint64_t pos) {
    BitStream s;
    s.vtbl = reinterpret_cast<const BitStreamVtbl*>(at(vtbl));
    d3priv::bits_iniciar(&s, g_tot + kGuarda, n);
    s.pos_bits = pos;
    return s;
}

// read buffer and position: short, at the end, past the end and roomy
BitStream stream_ler(Rng& rng) {
    lixo(rng);
    if (rng.u() % 4 == 0) std::memset(g_tot, 0xff, kTot);
    else if (rng.u() % 2) rng.fill(g_tot, kTot);
    const std::size_t n = rng.u() % 3 ? rng.ate(kMax) : rng.ate(5);
    std::uint64_t pos = rng.ate(n * 8 + 9);
    if (rng.u() % 4 == 0) pos = 0;
    return stream(kVtblDec, n, pos);
}

// write position: roomy, at the edge of the space (+-3 bits) and without space
BitStream stream_gravar(Rng& rng, std::uint64_t custo) {
    lixo(rng);
    const std::size_t n = rng.u() % 4 ? kMax : rng.ate(8);
    const std::uint64_t lim = n * 8;
    std::uint64_t pos = rng.ate(lim);
    if (rng.u() % 3 == 0) {
        const std::int64_t b = static_cast<std::int64_t>(lim) - static_cast<std::int64_t>(custo) +
                               static_cast<std::int64_t>(rng.ate(6)) - 3;
        pos = b < 0 ? 0 : static_cast<std::uint64_t>(b);
    }
    return stream(kVtblEnc, n, pos);
}

// runs original and ours from the same state and compares everything
template <class O, class N>
const char* compara(BitStream& s, AttrVal& v, O original, N nossa, int& ret) {
    std::uint8_t antes[kTot], depois[kTot];
    std::memcpy(antes, g_tot, kTot);
    BitStream so = s, sn = s;
    AttrVal vo = v, vn = v;
    g_orig_log = 0;
    d3priv::g_bits_log_range = 0;
    const int ro = original(&so, &vo);
    const std::uint64_t log_o = g_orig_log + d3priv::g_bits_log_range;
    std::memcpy(depois, g_tot, kTot);
    std::memcpy(g_tot, antes, kTot);
    g_orig_log = 0;
    d3priv::g_bits_log_range = 0;
    const int rn = nossa(&sn, &vn);
    const std::uint64_t log_n = g_orig_log + d3priv::g_bits_log_range;
    g_logs += log_o;
    ret = ro;
    const char* dif = nullptr;
    if (ro != rn) dif = "ret";
    else if (so.vtbl != sn.vtbl || so.dados != sn.dados || so.limite_bits != sn.limite_bits ||
             so.pos_bits != sn.pos_bits)
        dif = "stream";
    else if (std::memcmp(depois, g_tot, kTot) != 0) dif = "buffer";
    else if (std::memcmp(&vo, &vn, sizeof vo) != 0) dif = "attrval";
    else if (log_o != log_n) dif = "log";
    s = so;
    v = vo;
    return dif;
}

std::uint64_t custo(const AttrCompressor& c, const AttrVal& v) {
    if (c.tipo == 1) return c.p20;
    if (c.tipo == 4) return (v.val.f < 65536.0f && v.val.f > -65536.0f) ? 17 : 33;
    return static_cast<std::uint32_t>(c.p18);
}

void diferencial_classes(Rng& rng, long N) {
    for (const Classe& k : kClasses) {
        const std::string nl = std::string("A ler ") + k.nome, ng = std::string("A gravar ") + k.nome;
        for (long i = 0; i < N; i++) {
            const AttrCompressor c = sintetiza(rng, k, false);
            AttrVal v;
            rng.fill(&v, sizeof v);
            BitStream s = stream_ler(rng);
            int ret;
            const char* dif = compara(
                s, v, [&](BitStream* a, AttrVal* b) { return orig<FnLer>(k.va_ler)(&c, a, b); },
                [&](BitStream* a, AttrVal* b) { return k.ler(&c, a, b); }, ret);
            registra(nl, dif, i, ret);
        }
        for (long i = 0; i < N; i++) {
            const AttrCompressor c = sintetiza(rng, k, false);
            AttrVal v = valor(rng, c);
            BitStream s = stream_gravar(rng, custo(c, v));
            int ret;
            const char* dif = compara(
                s, v, [&](BitStream* a, AttrVal* b) { return orig<FnGravar>(k.va_gravar)(&c, a, b); },
                [&](BitStream* a, AttrVal* b) { return k.gravar(&c, a, b); }, ret);
            registra(ng, dif, i, ret);
        }
    }
}

std::uint32_t volta_esperada(const AttrCompressor& c, const AttrVal& v) {
    const bool meio = c.tipo == 3 || (c.tipo == 4 && v.val.f < 65536.0f && v.val.f > -65536.0f);
    if (!meio) return v.val.u;
    std::uint16_t h;
    d3priv::float_para_half(&h, v.val.f);
    const float f = d3priv::half_para_float(&h);
    std::uint32_t u;
    std::memcpy(&u, &f, 4);
    return u;
}

// writes (original/ours) and reads (original/ours); g/l receive the side
template <class G, class L>
void volta(Rng& rng, const std::string& nome, long id, const AttrCompressor& c, const AttrVal& v, G g, L l) {
    for (int gw = 0; gw < 2; gw++) {
        lixo(rng);
        const std::uint64_t ini = rng.ate(128);
        BitStream s = stream(kVtblEnc, kMax, ini);
        if (g(gw != 0, &s, &v) != 1) return registra(nome, "ret-grava", id);
        const std::uint64_t fim = s.pos_bits;
        for (int rd = 0; rd < 2; rd++) {
            BitStream r = stream(kVtblDec, kMax, ini);
            AttrVal lido = v;
            lido.val.u = static_cast<std::uint32_t>(rng.u());
            if (l(rd != 0, &r, &lido) != 0) return registra(nome, "ret-le", id);
            if (r.pos_bits != fim) return registra(nome, "pos", id);
            if (lido.val.u != volta_esperada(c, v)) return registra(nome, "valor", id);
        }
    }
    registra(nome, nullptr, id);
}

void volta_classes(Rng& rng, long N) {
    for (const Classe& k : kClasses) {
        const std::string nome = std::string("B ") + k.nome;
        for (long i = 0; i < N; i++) {
            const AttrCompressor c = sintetiza(rng, k, true);
            const AttrVal v = valor(rng, c);
            volta(
                rng, nome, i, c, v,
                [&](bool n, BitStream* s, const AttrVal* a) {
                    return n ? k.gravar(&c, s, a) : orig<FnGravar>(k.va_gravar)(&c, s, a);
                },
                [&](bool n, BitStream* s, AttrVal* a) {
                    return n ? k.ler(&c, s, a) : orig<FnLer>(k.va_ler)(&c, s, a);
                });
        }
    }
}

// ---------------------------------------------------------------- dispatch
const AttrCompressor* entrada(std::uint32_t i) {
    const AttrCompressor* c;
    std::memcpy(&c, at(kTabela + std::uint64_t{i} * 0x40 + 0x30), 8);
    return c;
}
void define_entrada(std::uint32_t i, const AttrCompressor* c) {
    std::memcpy(at(kTabela + std::uint64_t{i} * 0x40 + 0x30), &c, 8);
}

int orig_attr_ler(BitStream* s, AttrVal* v) {
    troca_slots(false);
    return orig<int(MS*)(BitStream*, AttrVal*)>(0x1408c00c0)(s, v);
}
int nossa_attr_ler(BitStream* s, AttrVal* v) {
    troca_slots(true);
    const int r = d3priv::attr_ler(s, v);
    troca_slots(false);
    return r;
}
int orig_attr_gravar(BitStream* s, const AttrVal* v) {
    troca_slots(false);
    return orig<int(MS*)(BitStream*, const AttrVal*)>(0x1408c0160)(s, v);
}
int nossa_attr_gravar(BitStream* s, const AttrVal* v) {
    troca_slots(true);
    const int r = d3priv::attr_gravar(s, v);
    troca_slots(false);
    return r;
}

// ids with compressor (init stores NULL in some; 8c0160 does not test null)
std::vector<std::uint32_t> g_validos;

// each id with a compressor at least once, then random
std::uint32_t id_valido(Rng& rng, long i) {
    const std::size_t n = g_validos.size();
    return g_validos[static_cast<std::size_t>(i) < n ? static_cast<std::size_t>(i) : rng.ate(n - 1)];
}

void despacho(Rng& rng, long N) {
    // entries right after the table get a valid compressor: without this the limit
    // 0x5CC is not observable (the following memory is zero and the null branch gives 2 as well)
    for (std::uint32_t i = kIds; i < kIds + 3; i++) define_entrada(i, entrada(0));
    // read: all valid ids, then random (valid, edge and invalid)
    for (long i = 0; i < N; i++) {
        AttrVal v;
        rng.fill(&v, sizeof v);
        if (i < static_cast<long>(kIds)) v.id = static_cast<std::uint32_t>(i);
        else if (rng.u() % 4) v.id = static_cast<std::uint32_t>(rng.ate(kIds - 1));
        else if (rng.u() % 2) v.id = kIds - 3 + static_cast<std::uint32_t>(rng.ate(6));
        BitStream s = stream_ler(rng);
        int ret;
        const char* dif = compara(s, v, orig_attr_ler, nossa_attr_ler, ret);
        registra("A 8c00c0 attr_ler", dif, i, ret);
    }
    // read with null compressor
    for (long i = 0; i < N; i++) {
        AttrVal v;
        rng.fill(&v, sizeof v);
        v.id = static_cast<std::uint32_t>(rng.ate(kIds - 1));  // includes the real nulls
        const AttrCompressor* antigo = entrada(v.id);
        define_entrada(v.id, nullptr);
        BitStream s = stream_ler(rng);
        int ret;
        const std::uint32_t id = v.id;
        const char* dif = compara(s, v, orig_attr_ler, nossa_attr_ler, ret);
        define_entrada(id, antigo);
        registra("A 8c00c0 compressor nulo", dif, i, ret);
    }
    // write: id only counts in the low 12 bits (the original does not test)
    for (long i = 0; i < N; i++) {
        const std::uint32_t id = id_valido(rng, i);
        const AttrCompressor& c = *entrada(id);
        AttrVal v = valor(rng, c);
        v.id = id | (rng.u() % 2 ? static_cast<std::uint32_t>(rng.u()) << 12 : 0);
        BitStream s = stream_gravar(rng, custo(c, v));
        int ret;
        const char* dif = compara(s, v, orig_attr_gravar, nossa_attr_gravar, ret);
        registra("A 8c0160 attr_gravar", dif, i, ret);
    }
    // write at an index past the table (0x5CD..0xFFF): plants a compressor and restores it
    for (long i = 0; i < N; i++) {
        const std::uint32_t idx = kIds + static_cast<std::uint32_t>(rng.ate(0xfff - kIds));
        const Classe& k = kClasses[rng.ate(3)];
        const AttrCompressor c = sintetiza(rng, k, true);
        AttrVal v = valor(rng, c);
        v.id = idx | (rng.u() % 2 ? static_cast<std::uint32_t>(rng.u()) << 12 : 0);
        const AttrCompressor* antigo = entrada(idx);
        define_entrada(idx, &c);
        BitStream s = stream_gravar(rng, custo(c, v));
        int ret;
        const char* dif = compara(s, v, orig_attr_gravar, nossa_attr_gravar, ret);
        define_entrada(idx, antigo);
        registra("A 8c0160 indice alem da tabela", dif, i, ret);
    }
    // round trip through the dispatch
    for (long i = 0; i < N; i++) {
        const std::uint32_t id = id_valido(rng, i);
        const AttrCompressor& c = *entrada(id);
        AttrVal v = valor(rng, c);
        v.id = id;
        volta(
            rng, "B despacho 8c0160/8c00c0", i, c, v,
            [](bool n, BitStream* s, const AttrVal* a) { return (n ? nossa_attr_gravar : orig_attr_gravar)(s, a); },
            [](bool n, BitStream* s, AttrVal* a) { return (n ? nossa_attr_ler : orig_attr_ler)(s, a); });
    }
    // accessor and key
    for (long i = 0; i < N; i++) {
        const std::uint32_t chave = static_cast<std::uint32_t>(rng.u());
        const AttrCompressor* o = orig<const AttrCompressor*(MS*)(std::uint32_t)>(0x14077c4f0)(chave);
        registra("A 77c4f0 compressor_de", o == d3priv::attr_compressor_de(chave) ? nullptr : "ptr", i);
        AttrVal v;
        rng.fill(&v, sizeof v);
        if (rng.u() % 3 == 0) v.tem_param = 0;
        std::uint32_t ko = 0xa5a5a5a5u, kn = 0xa5a5a5a5u;
        std::uint32_t* ro = orig<std::uint32_t*(MS*)(std::uint32_t*, const AttrVal*)>(0x1408c0080)(&ko, &v);
        std::uint32_t* rn = d3priv::attr_chave(&kn, &v);
        registra("A 8c0080 attr_chave", ro == &ko && rn == &kn && ko == kn ? nullptr : "chave", i);
    }
}

// ---------------------------------------------------------------- abort (fork)
struct Comp {
    BitStream s;
    std::uint8_t tot[kTot];
};
Comp* g_comp;

int filho(bool nossa, const AttrCompressor& c, const AttrVal& v, std::uint64_t pos, const std::uint8_t* ini) {
    std::memcpy(g_comp->tot, ini, kTot);
    g_comp->s.vtbl = reinterpret_cast<const BitStreamVtbl*>(at(kVtblEnc));
    d3priv::bits_iniciar(&g_comp->s, g_comp->tot + kGuarda, kMax);
    g_comp->s.pos_bits = pos;
    const pid_t p = fork();
    if (p < 0) std::abort();
    if (p == 0) {
        if (nossa) d3priv::attr_boundedint_gravar(&c, &g_comp->s, &v);
        else orig<FnGravar>(0x1408c0530)(&c, &g_comp->s, &v);
        _exit(0);
    }
    int st = 0;
    waitpid(p, &st, 0);
    return WIFEXITED(st) ? WEXITSTATUS(st) : 1000 + WTERMSIG(st);
}

void aborts(Rng& rng, long F) {
    for (long i = 0; i < F; i++) {
        AttrCompressor c = sintetiza(rng, kClasses[1], true);
        if (c.p18 == INT32_MIN && c.p1c == INT32_MAX) c.p1c = 0;
        AttrVal v = valor(rng, c);
        do {
            v.val.i = static_cast<std::int32_t>(rng.u());
            if (rng.u() & 1)  // just past the edge
                v.val.u = (rng.u() & 1) ? static_cast<std::uint32_t>(c.p18) - 1
                                        : static_cast<std::uint32_t>(c.p1c) + 1;
        } while (v.val.i >= c.p18 && v.val.i <= c.p1c);
        std::uint8_t ini[kTot], fim[kTot];
        rng.fill(ini, kTot);
        const std::uint64_t pos = rng.ate(256);
        const int eo = filho(false, c, v, pos, ini);
        const BitStream so = g_comp->s;
        std::memcpy(fim, g_comp->tot, kTot);
        const int en = filho(true, c, v, pos, ini);
        const bool ok = eo == kSaidaAbort && en == kSaidaAbort && so.pos_bits == g_comp->s.pos_bits &&
                        std::memcmp(fim, g_comp->tot, kTot) == 0;
        registra("C 8c0530 fora da faixa", ok ? nullptr : "saida", i);
    }
}

// inventory of the real table and check against l2f
bool confere_tabela() {
    std::map<int, int> por_tipo;
    std::map<std::pair<std::int32_t, std::int32_t>, int> pares;
    std::set<const AttrCompressor*> objs;
    long bits_errados = 0;
    for (std::uint32_t i = 0; i < kIds; i++) {
        const AttrCompressor* c = entrada(i);
        if (!c) continue;
        g_validos.push_back(i);
        const Classe& k = classe_de(c->tipo);
        if (reinterpret_cast<const char*>(c->vtbl) != at(k.vtbl)) {
            std::printf("entrada %u: vtable inesperada\n", i);
            return false;
        }
        ++por_tipo[c->tipo];
        objs.insert(c);
        if (c->tipo == 1) {
            ++pares[{c->p18, c->p1c}];
            bits_errados += c->p20 != bits_da_faixa(static_cast<std::uint32_t>(c->p1c - c->p18));
        }
    }
    std::printf("ids sem compressor (%zu):", std::size_t{kIds} - g_validos.size());
    for (std::uint32_t i = 0; i < kIds; i++)
        if (!entrada(i)) std::printf(" 0x%x", i);
    std::printf("\n");
    int faltam = 0;
    for (const auto& p : kPares) faltam += !pares.count({p[0], p[1]});
    std::printf("tabela: %u ids, %zu objetos; uncompressed=%d boundedint=%d float16=%d floatvar=%d; "
                "pares=%zu (fora do l2f: %d faltando), bits incoerentes=%ld, allocs=%ld\n",
                kIds, objs.size(), por_tipo[0], por_tipo[1], por_tipo[3], por_tipo[4], pares.size(), faltam,
                bits_errados, g_allocs);
    return pares.size() == 35 && faltam == 0 && bits_errados == 0;
}

}  // namespace

int main(int argc, char** argv) {
    const char* exe = nullptr;
    long N = 200000, F = 2000;
    std::uint64_t seed = 7;
    for (int i = 1; i < argc; i++) {
        if (std::strcmp(argv[i], "--seed") == 0 && i + 1 < argc) seed = std::strtoull(argv[++i], nullptr, 10);
        else if (std::strcmp(argv[i], "--filhos") == 0 && i + 1 < argc) F = std::strtol(argv[++i], nullptr, 10);
        else if (!exe) exe = argv[i];
        else N = std::strtol(argv[i], nullptr, 10);
    }
    if (!exe) {
        std::fprintf(stderr, "uso: %s <exe> [N] [--seed S] [--filhos F]\n", argv[0]);
        return 2;
    }
    if (!carrega(exe) || !teb_falso()) {
        std::fprintf(stderr, "falha ao mapear %s / montar TEB\n", exe);
        return 2;
    }
    d3priv::g_bits_abort = &abort_nosso;
    d3priv::g_attr_tabela = reinterpret_cast<const unsigned char*>(at(kTabela));

    // the vtable slots need to be the addresses we claim to validate
    for (const Classe& k : kClasses) {
        const std::uint64_t* v = reinterpret_cast<const std::uint64_t*>(at(k.vtbl));
        if (v[1] != k.va_gravar || v[2] != k.va_ler) {
            std::fprintf(stderr, "vtable %s inesperada\n", k.nome);
            return 2;
        }
    }
    // no relocation: image at the preferred base, the pointers are already valid
    orig<void(MS*)()>(kInitTabela)();
    if (!confere_tabela()) return 2;

    void* m = mmap(nullptr, sizeof(Comp), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    if (m == MAP_FAILED) return 2;
    g_comp = static_cast<Comp*>(m);

    Rng rng(seed);
    diferencial_classes(rng, N);
    volta_classes(rng, N);
    despacho(rng, N);
    aborts(rng, F);

    long casos = 0, difs = 0;
    for (const auto& [nome, c] : g_tab) {
        std::printf("%-32s %8ld casos %ld difs", nome.c_str(), c.casos, c.difs);
        if (c.ret0 + c.ret1 + c.ret2) std::printf(" | ret0=%ld ret1=%ld ret2=%ld", c.ret0, c.ret1, c.ret2);
        std::printf("\n");
        casos += c.casos;
        difs += c.difs;
    }
    std::printf("TOTAL (seed %llu): %ld casos, %ld diferencas (logs original=%llu)\n",
                (unsigned long long)seed, casos, difs, (unsigned long long)g_logs);
    return difs ? 1 : 0;
}
