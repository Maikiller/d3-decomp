// Phase 2 L2c/L2e: validates the 5 aggregates and the 5 vector ones of slot +0x108 against the
// originals, using the real TypeDescriptor instances (runs the exe initializers).
// Usage: desc_runner <exe> <func-nomeadas-tab.csv> [N] [--seed S] [--info]
// Plan: docs/F2-L2b-descritores.md. Linux x86-64 only.
// Compile (from the root): g++ -std=c++20 -O2 -Iinclude tools/desc_runner.cpp src/portable/bits.cpp
#include "d3priv/bits.hpp"

#include <asm/prctl.h>
#include <signal.h>
#include <sys/mman.h>
#include <sys/syscall.h>
#include <unistd.h>

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iterator>
#include <map>
#include <random>
#include <set>
#include <sstream>
#include <string>
#include <type_traits>
#include <vector>

using d3priv::BitStream;
using d3priv::BitStreamVtbl;
using d3priv::CampoDesc;
using d3priv::TipoDesc;

#define MS __attribute__((ms_abi))

namespace {

constexpr std::uint64_t kBase = 0x140000000ull;
constexpr std::uint64_t kVtblStream = 0x14105af38ull;
constexpr std::uint64_t kListaTipos = 0x14146f1d0ull;
constexpr std::uint64_t kVariante = 0x1413f6180ull;
constexpr std::uint64_t kCrtIni = 0x140fc2918ull, kCrtFim = 0x140fc6d10ull;

char* g_img = nullptr;
char* at(std::uint64_t va) { return g_img + (va - kBase); }

// ---------------------------------------------------------------- CRT stubs
std::uint64_t g_orig_log = 0;
int MS log_stub(void*, void*, void*, void*) {
    ++g_orig_log;
    return 0;
}
int MS atexit_stub(void*) { return 0; }
void MS init_cabecalho(int* g) {
    if (*g == 0) *g = -1;
}
void MS init_rodape(int* g) { *g = 1; }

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
    // RWX: the initializers write to .data/BSS
    void* m = mmap(reinterpret_cast<void*>(kBase), r(op + 56), PROT_READ | PROT_WRITE | PROT_EXEC,
                   MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
    if (m != reinterpret_cast<void*>(kBase)) return false;
    g_img = static_cast<char*>(m);
    for (int i = 0; i < ns; i++) {
        const std::size_t s = op + so + 40 * i;
        std::memcpy(g_img + r(s + 12), &d[r(s + 20)], std::min(r(s + 8), r(s + 16)));
    }
    desvia(0x140170f40, reinterpret_cast<void*>(&log_stub));
    desvia(0x140c71174, reinterpret_cast<void*>(&atexit_stub));
    desvia(0x140c70ed4, reinterpret_cast<void*>(&init_cabecalho));
    desvia(0x140c70e68, reinterpret_cast<void*>(&init_rodape));
    return true;
}

// fake TEB: [gs:0x58] -> TLS array; epoch (+0x60) = INT32_MIN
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

long inicializa(const char* csv) {
    std::ifstream f(csv);
    std::set<std::uint64_t> quer = {0x14002d0a0, 0x14002d0c0, 0x14004a860};
    std::string linha;
    while (std::getline(f, linha)) {
        std::stringstream ss(linha);
        std::string fn, tab, idx, nome;
        std::getline(ss, fn, ',');
        std::getline(ss, tab, ',');
        std::getline(ss, idx, ',');
        std::getline(ss, nome, ',');
        for (const char* p : {"reg_type_", "fields_", "init_VariantTypeDescriptor",
                              "init_TypeDescriptorClass"})
            if (nome.rfind(p, 0) == 0) quer.insert(std::strtoull(fn.c_str(), nullptr, 16));
    }
    long n = 0;
    for (std::uint64_t p = kCrtIni; p < kCrtFim; p += 8) {
        std::uint64_t fn;
        std::memcpy(&fn, at(p), 8);
        if (!quer.count(fn)) continue;
        reinterpret_cast<void(MS*)()>(fn)();
        ++n;
    }
    return n;
}

// bit pass (0x1408a60e0): vtbl[+0x118] on every field of every composite in the list
std::vector<TipoDesc*> passe_bits() {
    std::vector<TipoDesc*> lista;
    TipoDesc* t;
    std::memcpy(&t, at(kListaTipos), 8);
    while (t) {
        lista.push_back(t);
        for (CampoDesc* c = t->campos; c->nome; ++c)
            reinterpret_cast<void(MS*)(CampoDesc*)>(0x140189820)(c);
        std::memcpy(&t, reinterpret_cast<char*>(t) + 0x58, 8);
    }
    return lista;
}

// -------------------------------------------------------- type classification
enum class K { Folha, Stub, Struct, Fixo, Opcional, Var, Variante, Char };

std::uint64_t slot_ler(const TipoDesc* t) {
    return reinterpret_cast<std::uint64_t>(t->vtbl[0x108 / 8]);
}
std::map<const void*, std::uint64_t> g_slot_orig;  // vtbl -> original slot +0x108

K classe(const TipoDesc* t) {
    auto it = g_slot_orig.find(t->vtbl);
    const std::uint64_t f = it != g_slot_orig.end() ? it->second : slot_ler(t);
    switch (f) {
        case 0x1406f7e30: return K::Struct;
        case 0x1406f8090: return K::Fixo;
        case 0x1406f82b0: return K::Opcional;
        case 0x1406f8370: return K::Var;
        case 0x1406f84f0: return K::Variante;
        case 0x1406f7f60: return K::Char;
        // pure assert (types without bit reading) and purecall
        case 0x140185970: case 0x140187c80: case 0x1406f8340: case 0x1407316b0:
        case 0x140732bf0: case 0x140732e00: case 0x140733330: case 0x140c743a4: return K::Stub;
        default: return K::Folha;
    }
}

std::int32_t tamanho(const TipoDesc* t) {
    return reinterpret_cast<std::int32_t(MS*)(const TipoDesc*)>(t->vtbl[2])(t);
}

// testable tree: no stub and depth <= 16
bool testavel(const TipoDesc* t, const CampoDesc* d, int prof) {
    if (prof > 16) return false;
    switch (classe(t)) {
        case K::Stub: return false;
        case K::Struct:
            for (int i = 0; i + 1 < t->n_campos; i++)
                if (!testavel(t->campos[i].tipo, &t->campos[i], prof + 1)) return false;
            return true;
        case K::Fixo:
        case K::Opcional:
        case K::Var: return testavel(d->elemento, d, prof + 1);
        case K::Variante:
            for (const CampoDesc* c = t->campos; c->nome; ++c)
                if (!testavel(c->tipo, c, prof + 1)) return false;
            return true;
        default: return true;
    }
}

// bytes the type may touch starting from out
std::size_t extensao(const TipoDesc* t, const CampoDesc* d) {
    std::size_t m = 16;  // leaves: at most vetor4d
    switch (classe(t)) {
        case K::Struct:
            for (int i = 0; i + 1 < t->n_campos; i++) {
                const CampoDesc* c = &t->campos[i];
                m = std::max(m, c->offset + extensao(c->tipo, c));
            }
            m = std::max<std::size_t>(m, std::max(0, t->campos[t->n_campos - 1].offset));
            break;
        case K::Fixo: {
            const std::size_t es = tamanho(d->elemento), n = std::max(0, d->max_count);
            m = std::max(m, (n ? (n - 1) * es : 0) + extensao(d->elemento, d));
            m = std::max<std::size_t>(m, std::max(0, d->count_off + 4));
            break;
        }
        case K::Opcional:
            m = std::max<std::size_t>(tamanho(d->elemento) + 4, extensao(d->elemento, d));
            break;
        case K::Var: m = std::max(m, std::size_t(std::max(0, d->serialize_off)) + 8); break;
        case K::Variante:
            m = std::max<std::size_t>(m, t->disc_off + 4);
            for (const CampoDesc* c = t->campos; c->nome; ++c)
                m = std::max(m, c->offset + extensao(c->tipo, c));
            break;
        case K::Char: m = std::max<std::size_t>(m, std::max(0, d->max_count) + 1); break;
        default: break;
    }
    return m;
}

// ------------------------------------------------------------- out preparation
// Single region (slack before out, out, arenas) at the SAME address for both sides.
constexpr std::size_t kRegiao = std::size_t{256} << 20;
constexpr std::size_t kFolga = 4096;
char* g_reg = nullptr;

struct Patch {
    std::size_t pos;
    std::uint64_t val;
    int n;
};

struct Rng {
    std::mt19937_64 g;
    explicit Rng(std::uint64_t s) : g(s) {}
    std::uint64_t u() { return g(); }
    std::uint64_t ate(std::uint64_t n) { return g() % n; }
};

bool g_sem_tag = false;  // edge: variant with a discriminator outside the tags

struct Plano {
    Rng* rng = nullptr;
    std::vector<Patch> patches = {};
    std::size_t topo = 0;
    bool estourou = false;
    bool aleatorio = false;  // there is a variant: depends on the case

    std::size_t aloca(std::size_t n) {
        const std::size_t p = (topo + 15) & ~std::size_t{15};
        topo = p + n + 64;
        if (topo + 2 * kFolga > kRegiao) {
            estourou = true;
            topo = 0;
        }
        return p;
    }

    // Elements 1..n-1 get the same pointers as element 0 (common child
    // blocks). Only replicates what falls INSIDE the element: the child blocks are
    // further on in the arena and have already been prepared.
    void replica(std::size_t marca, std::size_t base, std::size_t es, std::size_t n) {
        const std::size_t fim = patches.size();
        for (std::size_t i = 1; i < n; i++)
            for (std::size_t k = marca; k < fim; k++) {
                Patch p = patches[k];
                if (p.pos < base || p.pos >= base + es) continue;
                p.pos += i * es;
                patches.push_back(p);
                if (patches.size() > (1u << 24)) {
                    estourou = true;
                    return;
                }
            }
    }

    void prepara(const TipoDesc* t, const CampoDesc* d, std::size_t base) {
        if (estourou) return;
        switch (classe(t)) {
            case K::Struct:
                for (int i = 0; i + 1 < t->n_campos; i++)
                    prepara(t->campos[i].tipo, &t->campos[i], base + t->campos[i].offset);
                break;
            case K::Fixo: {
                if (d->max_count <= 0) break;
                const std::size_t es = tamanho(d->elemento), m = patches.size();
                prepara(d->elemento, d, base);
                replica(m, base, es, d->max_count);
                break;
            }
            case K::Opcional: prepara(d->elemento, d, base); break;
            case K::Var: {
                const std::size_t es = tamanho(d->elemento);
                const std::size_t bloco = aloca(255 * es + extensao(d->elemento, d));
                patches.push_back({base, reinterpret_cast<std::uint64_t>(g_reg + bloco), 8});
                const std::size_t m = patches.size();
                prepara(d->elemento, d, bloco);
                replica(m, bloco, es, 256);
                break;
            }
            case K::Variante: {
                aleatorio = true;
                std::vector<std::int32_t> tags;
                for (const CampoDesc* c = t->campos; c->nome; ++c)
                    if (c->tag != -1) tags.push_back(c->tag);
                std::int32_t disc = static_cast<std::int32_t>(rng->u());
                if (rng->ate(4) == 0) disc = static_cast<std::int32_t>(rng->ate(20)) - 2;
                else if (!tags.empty() && rng->ate(8)) disc = tags[rng->ate(tags.size())];
                if (g_sem_tag) disc = 1000 + static_cast<std::int32_t>(rng->ate(1000));
                patches.push_back({base + t->disc_off, static_cast<std::uint32_t>(disc), 4});
                for (const CampoDesc* c = t->campos; c->nome; ++c)
                    if (c->tag == -1 || c->tag == disc) prepara(c->tipo, c, base + c->offset);
                break;
            }
            default: break;
        }
    }
};

// ---------------------------------------------------------------- "ours" side
std::map<std::uint64_t, long> g_chamadas;  // original slot -> calls into ours

template <auto F, class Out, std::uint64_t VA>
int MS thunk(const void* self, Out* out, const CampoDesc* d, BitStream* s) {
    static long* c = &g_chamadas[VA];
    ++*c;
    return F(const_cast<TipoDesc*>(static_cast<const TipoDesc*>(self)),
             reinterpret_cast<typename std::remove_pointer<Out>::type*>(out), d, s);
}

// adapters: the leaves take void* self
#define FOLHA(nome, T)                                                              \
    int ad_##nome(TipoDesc* self, T* out, const CampoDesc* d, BitStream* s) {       \
        return d3priv::nome(self, out, d, s);                                       \
    }
FOLHA(dt_float, float)
FOLHA(dt_float_raw, float)
FOLHA(dt_int, std::int32_t)
FOLHA(dt_uint_sem_minmax, std::uint32_t)
FOLHA(dt_byte, std::uint8_t)
FOLHA(dt_word, std::uint16_t)
FOLHA(dt_int64, std::int64_t)
FOLHA(dt_flag, std::uint32_t)
FOLHA(dt_chararray, char)

using FnLer = int(MS*)(const void*, char*, const CampoDesc*, BitStream*);
template <class F>
FnLer como_ler(F f) {
    return reinterpret_cast<FnLer>(f);
}

std::map<std::uint64_t, FnLer> nossas() {
    return {
        {0x1406f7eb0, como_ler(&thunk<ad_dt_float, float, 0x1406f7eb0>)},
        {0x140732150, como_ler(&thunk<ad_dt_float_raw, float, 0x140732150>)},
        {0x1406f8290, como_ler(&thunk<ad_dt_int, std::int32_t, 0x1406f8290>)},
        {0x1406f8000, como_ler(&thunk<ad_dt_int, std::int32_t, 0x1406f8000>)},
        {0x1406f8330, como_ler(&thunk<ad_dt_uint_sem_minmax, std::uint32_t, 0x1406f8330>)},
        {0x1406f7ed0, como_ler(&thunk<ad_dt_byte, std::uint8_t, 0x1406f7ed0>)},
        {0x1406f8460, como_ler(&thunk<ad_dt_word, std::uint16_t, 0x1406f8460>)},
        {0x1406f81f0, como_ler(&thunk<ad_dt_int64, std::int64_t, 0x1406f81f0>)},
        {0x1406f8190, como_ler(&thunk<ad_dt_flag, std::uint32_t, 0x1406f8190>)},
        {0x1406f7f60, como_ler(&thunk<ad_dt_chararray, char, 0x1406f7f60>)},
        {0x1406f7e30, como_ler(&thunk<d3priv::dt_struct, char, 0x1406f7e30>)},
        {0x1406f8090, como_ler(&thunk<d3priv::dt_fixedarray, char, 0x1406f8090>)},
        {0x1406f82b0, como_ler(&thunk<d3priv::dt_optional, char, 0x1406f82b0>)},
        {0x1406f8370, como_ler(&thunk<d3priv::dt_variablearray, char, 0x1406f8370>)},
        {0x1406f84f0, como_ler(&thunk<d3priv::dt_variant, char, 0x1406f84f0>)},
        {0x140185c80, como_ler(&thunk<d3priv::dt_ivector2d, char, 0x140185c80>)},
        {0x140186020, como_ler(&thunk<d3priv::dt_vector2d, char, 0x140186020>)},
        {0x140186480, como_ler(&thunk<d3priv::dt_vector3d, char, 0x140186480>)},
        {0x1401869c0, como_ler(&thunk<d3priv::dt_vector4d, char, 0x1401869c0>)},
        {0x140188070, como_ler(&thunk<d3priv::dt_rgbacolor, char, 0x140188070>)},
    };
}
std::map<std::uint64_t, FnLer> g_nossas;

// writes (or restores) the pointers in slot +0x108 of the classes
void troca_slots(bool nosso) {
    for (auto& [vtbl, orig] : g_slot_orig) {
        auto it = g_nossas.find(orig);
        if (it == g_nossas.end()) continue;
        void** slot = static_cast<void**>(const_cast<void*>(vtbl)) + 0x108 / 8;
        *slot = nosso ? reinterpret_cast<void*>(it->second) : reinterpret_cast<void*>(orig);
    }
}

// ------------------------------------------------------------------ differential
struct Alvo {
    const TipoDesc* tipo;
    const CampoDesc* campo;
    // preparation cache (without variant)
    std::size_t topo = 0, ini_out = 0;
    std::vector<Patch> patches = {};
    int estado = 0;  // 0 not measured, 1 cache, 2 redo per case, 3 too big
};

long g_difs = 0, g_casos = 0;
const char* g_atual = "";
long g_caso_atual = 0;
const char* g_lado = "preparo";

void segv(int) {
    char b[160];
    int n = std::snprintf(b, sizeof b, "CRASH em %s caso=%ld lado=%s\n", g_atual, g_caso_atual, g_lado);
    if (write(1, b, n) < 0) _exit(4);
    _exit(3);
}

std::vector<std::uint8_t> g_ruido, g_antes, g_depois;
const BitStreamVtbl* g_vtbl_stream;

struct Caso {
    std::vector<std::uint8_t> buf;
    std::uint64_t pos = 0;
};

void gera_stream(Rng& rng, Caso& c) {
    const std::uint64_t t = rng.ate(16);
    const std::size_t n = t < 4 ? rng.ate(9) : t < 8 ? rng.ate(65) : t < 14 ? rng.ate(2049) : rng.ate(16385);
    c.buf.assign(n, 0);
    const std::uint64_t modo = rng.ate(4);
    for (std::size_t i = 0; i < n; i++) {
        const std::uint64_t r = rng.u();
        if (modo == 0)
            c.buf[i] = static_cast<std::uint8_t>(r);
        else if (modo == 1)  // almost all zero
            c.buf[i] = (r & 0xf00) ? 0 : static_cast<std::uint8_t>(r);
        else if (modo == 2)  // small bytes (valid counts, strings without zero)
            c.buf[i] = static_cast<std::uint8_t>(1 + (r % 3));
        else  // sparse zeros, one bit at a time
            c.buf[i] = static_cast<std::uint8_t>(1u << (r & 7));
    }
    c.pos = rng.ate(8) == 0 ? rng.ate(n * 8 + 17) : 0;
}

struct Placar {
    long casos = 0, difs = 0, ok = 0, erro2 = 0, outro = 0, pulados = 0;
    std::uint64_t log = 0;
    std::size_t maior = 0;
};

// runs one case; false = target too big (not counted)
bool caso(Rng& rng, Alvo& a, Caso& c, Placar& p, long id) {
    static Plano pl;
    if (a.estado == 3) return false;
    const std::vector<Patch>* patches = &a.patches;
    std::size_t topo = a.topo;
    if (a.estado != 1) {
        pl.rng = &rng;
        pl.patches.clear();
        pl.estourou = pl.aleatorio = false;
        pl.topo = 0;
        pl.aloca(kFolga);
        const std::size_t ini = pl.aloca(extensao(a.tipo, a.campo));
        pl.prepara(a.tipo, a.campo, ini);
        if (pl.estourou) {
            a.estado = 3;
            return false;
        }
        a.ini_out = ini;
        topo = pl.topo + kFolga;
        if (pl.aleatorio) {
            a.estado = 2;
            patches = &pl.patches;
        } else {
            a.estado = 1;
            a.topo = topo;
            a.patches = pl.patches;
        }
    }
    p.maior = std::max(p.maior, topo);

    // initial pattern: zero or noise
    if (rng.ate(2))
        std::memset(g_reg, 0, topo);
    else {
        const std::size_t passo = g_ruido.size() / 2;
        for (std::size_t o = 0; o < topo; o += passo)
            std::memcpy(g_reg + o, g_ruido.data() + rng.ate(passo), std::min(passo, topo - o));
    }
    for (const Patch& q : *patches) std::memcpy(g_reg + q.pos, &q.val, q.n);
    g_antes.assign(g_reg, g_reg + topo);

    char* out = g_reg + a.ini_out;
    BitStream so{g_vtbl_stream, c.buf.data(), c.buf.size() * 8, c.pos};
    BitStream sn = so;
    const std::uint64_t slot = g_slot_orig.at(a.tipo->vtbl);

    g_orig_log = 0;
    d3priv::g_bits_log_range = 0;
    g_lado = "original";
    const int ro = reinterpret_cast<FnLer>(slot)(a.tipo, out, a.campo, &so);
    const std::uint64_t log_o = g_orig_log + d3priv::g_bits_log_range;
    g_depois.assign(g_reg, g_reg + topo);

    std::memcpy(g_reg, g_antes.data(), topo);
    g_orig_log = 0;
    d3priv::g_bits_log_range = 0;
    g_lado = "nossa";
    troca_slots(true);
    const int rn = g_nossas.at(slot)(a.tipo, out, a.campo, &sn);
    troca_slots(false);
    g_lado = "preparo";
    const std::uint64_t log_n = g_orig_log + d3priv::g_bits_log_range;

    const char* dif = nullptr;
    if (ro != rn) dif = "ret";
    else if (so.pos_bits != sn.pos_bits || so.limite_bits != sn.limite_bits || so.dados != sn.dados ||
             so.vtbl != sn.vtbl)
        dif = "stream";
    else if (std::memcmp(g_reg, g_depois.data(), topo) != 0) dif = "out/arena";
    else if (log_o != log_n) dif = "log";

    ++p.casos;
    ++g_casos;
    p.log += log_o;
    ++(ro == 0 ? p.ok : ro == 2 ? p.erro2 : p.outro);
    if (dif) {
        if (p.difs < 8)
            std::printf("  DIF %s [%s] caso=%ld tipo=%s ret=%d/%d pos=%llu/%llu\n", g_atual, dif, id,
                        a.tipo->nome, ro, rn, (unsigned long long)so.pos_bits,
                        (unsigned long long)sn.pos_bits);
        ++p.difs;
        ++g_difs;
    }
    return true;
}

void imprime(const char* nome, const Placar& p, std::size_t alvos, long cobertos) {
    std::printf("%-34s casos=%ld difs=%ld | ret0=%ld ret2=%ld outro=%ld log=%llu | alvos=%ld/%zu "
                "pulados=%ld maior=%zuKiB\n",
                nome, p.casos, p.difs, p.ok, p.erro2, p.outro, (unsigned long long)p.log, cobertos,
                alvos, p.pulados, p.maior >> 10);
    std::fflush(stdout);
}

// N cases over the targets (each at least once, then random)
void roda(const char* nome, std::vector<Alvo>& alvos, long N, std::uint64_t seed) {
    Rng rng(seed);
    Placar p;
    Caso c;
    g_atual = nome;
    std::vector<char> coberto(alvos.size(), 0);
    if (alvos.empty()) {
        std::printf("%s: SEM ALVOS\n", nome);
        ++g_difs;
        return;
    }
    long tentativas = 0;
    for (long i = 0; p.casos < N && tentativas < 2 * N + static_cast<long>(alvos.size()); i++) {
        ++tentativas;
        g_caso_atual = i;
        const std::size_t k = i < static_cast<long>(alvos.size()) ? i : rng.ate(alvos.size());
        Alvo& a = alvos[k];
        // targets with a huge region: sampled less often
        if (coberto[k] && a.topo > (std::size_t{256} << 10) && rng.ate(a.topo >> 18) != 0) continue;
        gera_stream(rng, c);
        if (caso(rng, a, c, p, i)) coberto[k] = 1;
        else ++p.pulados;
    }
    long cob = 0, grandes = 0;
    for (char x : coberto) cob += x;
    for (const Alvo& a : alvos) grandes += a.estado == 3;
    p.pulados = grandes;
    imprime(nome, p, alvos.size(), cob);
    if (p.casos < N) {
        std::printf("  FALTARAM casos (%ld < %ld)\n", p.casos, N);
        ++g_difs;
    }
}

// Edges: mutated copy of the descriptor/field
template <class Mut>
void borda(const char* nome, const std::vector<Alvo>& base, long N, std::uint64_t seed, Mut muta) {
    Rng rng(seed);
    Placar p;
    Caso c;
    g_atual = nome;
    static CampoDesc campo;
    static unsigned char tipo[0x68];
    static_assert(sizeof tipo >= 0x60);
    for (long i = 0; p.casos < N && i < 4 * N; i++) {
        g_caso_atual = i;
        const Alvo& o = base[rng.ate(base.size())];
        Alvo a{o.tipo, o.campo};
        gera_stream(rng, c);
        muta(rng, a, c, campo, tipo);
        if (!caso(rng, a, c, p, i)) ++p.pulados;
    }
    imprime(nome, p, base.size(), static_cast<long>(base.size()));
}

// ------------------------------------------------------------------- vector ones
struct Vetor {
    const char* nome;
    std::uint64_t inst, slot, global;  // global 0 = no int branch (RGBA)
    int n;
};
constexpr std::uint64_t kTipoFloat = 0x1413e03b8ull, kTipoInt = 0x1413e0398ull;
constexpr Vetor kVetores[] = {
    {"ivector2d:185c80", 0x1413e0860, 0x140185c80, 0x14146e280, 2},
    {"vector2d:186020", 0x1413e0898, 0x140186020, 0x14146e290, 2},
    {"vector3d:186480", 0x1413e08d0, 0x140186480, 0x14146e2a0, 3},
    {"vector4d:1869c0", 0x1413e0908, 0x1401869c0, 0x14146e2b0, 4},
    {"rgbacolor:188070", 0x14146f190, 0x140188070, 0, 4},
};

const std::uint64_t* global_u64(std::uint64_t va) { return reinterpret_cast<const std::uint64_t*>(at(va)); }

// MinMax limit: mixes values that accept, that reject and specials
std::int32_t limite(Rng& r, bool real, bool maximo) {
    if (r.ate(8) == 0) return static_cast<std::int32_t>(r.u());
    if (!real) {
        const std::int32_t v = static_cast<std::int32_t>(r.ate(5000));
        return maximo ? v : v - 4000;
    }
    const float esp[] = {__builtin_inff(), __builtin_nanf(""), 0.0f};
    float v = r.ate(4) == 0 ? esp[r.ate(3)] : static_cast<float>(r.ate(100000));
    if (!maximo) v = -v;
    std::int32_t i;
    std::memcpy(&i, &v, 4);
    return i;
}

void roda_vetores(long N, std::uint64_t seed) {
    std::uint64_t k = 20;
    for (const Vetor& v : kVetores) {
        const TipoDesc* t = reinterpret_cast<const TipoDesc*>(at(v.inst));
        if (g_slot_orig.at(t->vtbl) != v.slot) {
            std::printf("%s: instancia com slot inesperado\n", v.nome);
            ++g_difs;
            continue;
        }
        const bool real = !v.global || *global_u64(v.global) == *global_u64(kTipoFloat);
        std::printf("%s nome=%s ramo=%s\n", v.nome, t->nome, real ? "float" : "int");
        for (int i = 0; i < v.n; i++) {
            const CampoDesc& c = t->campos[i];
            std::printf("  comp %s tipo=%s bits=%d flags=0x%x\n", c.nome, c.tipo->nome, c.bits, c.flags);
        }

        std::vector<Alvo> alvo = {{t, nullptr}};
        roda(v.nome, alvo, N, seed * 101 + ++k);

        // mutated components: bits, half, MinMax (covers ret 2 and the order of errors)
        auto muta = [&v](bool ramo_float) {
            return [&v, ramo_float](Rng& r, Alvo& a, Caso&, CampoDesc&, unsigned char* tipo) {
                static CampoDesc comps[4];
                std::memcpy(tipo, a.tipo, 0x38);
                for (int i = 0; i < v.n; i++) {
                    CampoDesc& c = comps[i];
                    c = a.tipo->campos[i];
                    c.bits = static_cast<std::int16_t>(r.ate(3) == 0 ? r.ate(33) : r.ate(2) ? 16 : 32);
                    c.flags = static_cast<unsigned char>((r.u() & 0x90) | (c.flags & 0x6f));
                    c.min_i = limite(r, ramo_float, false);
                    c.max_i = limite(r, ramo_float, true);
                }
                TipoDesc* copia = reinterpret_cast<TipoDesc*>(tipo);
                copia->campos = comps;
                a.tipo = copia;
            };
        };
        const std::string n_mut = std::string(v.nome) + " mutado";
        borda(n_mut.c_str(), alvo, N / 2, seed * 101 + ++k, muta(real));

        if (!v.global) continue;
        // opposite branch: swaps the global (valid for both sides) and restores
        std::uint64_t* g = reinterpret_cast<std::uint64_t*>(at(v.global));
        const std::uint64_t antigo = *g;
        *g = *global_u64(real ? kTipoInt : kTipoFloat);
        const std::string n_inv = std::string(v.nome) + " ramo invertido";
        borda(n_inv.c_str(), alvo, N / 2, seed * 101 + ++k, muta(!real));
        *g = antigo;
    }
}

}  // namespace

int main(int argc, char** argv) {
    const char* exe = nullptr;
    const char* csv = nullptr;
    long N = 200000;
    std::uint64_t seed = 7;
    bool info = false;
    for (int i = 1; i < argc; i++) {
        if (std::strcmp(argv[i], "--seed") == 0 && i + 1 < argc) seed = std::strtoull(argv[++i], nullptr, 10);
        else if (std::strcmp(argv[i], "--info") == 0) info = true;
        else if (!exe) exe = argv[i];
        else if (!csv) csv = argv[i];
        else N = std::strtol(argv[i], nullptr, 10);
    }
    if (!exe || !csv) {
        std::fprintf(stderr, "uso: %s <exe> <func-nomeadas-tab.csv> [N] [--seed S] [--info]\n", argv[0]);
        return 2;
    }
    if (!carrega(exe) || !teb_falso()) {
        std::fprintf(stderr, "falha ao mapear %s / montar TEB\n", exe);
        return 2;
    }
    signal(SIGSEGV, segv);
    signal(SIGILL, segv);
    signal(SIGTRAP, segv);
    g_atual = "init";
    const long n_ini = inicializa(csv);
    g_atual = "passe_bits";
    std::vector<TipoDesc*> lista = passe_bits();
    std::printf("inicializadores=%ld compostos=%zu\n", n_ini, lista.size());

    // closure of the reachable types -> vtables and fields per aggregate
    std::vector<const TipoDesc*> fila(lista.begin(), lista.end());
    fila.push_back(reinterpret_cast<TipoDesc*>(at(kVariante)));
    for (const Vetor& v : kVetores) fila.push_back(reinterpret_cast<TipoDesc*>(at(v.inst)));
    std::set<const TipoDesc*> visto(fila.begin(), fila.end());
    std::vector<const CampoDesc*> campos;
    for (std::size_t i = 0; i < fila.size(); i++) {
        const TipoDesc* t = fila[i];
        g_slot_orig.emplace(t->vtbl, slot_ler(t));
        const K k = classe(t);
        if (k != K::Struct && k != K::Variante) continue;
        for (const CampoDesc* c = t->campos; c->nome; ++c) {
            campos.push_back(c);
            if (visto.insert(c->tipo).second) fila.push_back(c->tipo);
            const K ck = classe(c->tipo);
            if ((ck == K::Fixo || ck == K::Opcional || ck == K::Var) && visto.insert(c->elemento).second)
                fila.push_back(c->elemento);
        }
    }
    g_nossas = nossas();
    d3priv::g_vetor = {global_u64(kTipoFloat), global_u64(0x14146e280), global_u64(0x14146e290),
                       global_u64(0x14146e2a0), global_u64(0x14146e2b0)};
    g_vtbl_stream = reinterpret_cast<const BitStreamVtbl*>(at(kVtblStream));

    std::vector<Alvo> a_struct, a_fixo, a_opc, a_var, a_variante;
    long fora_struct = 0, fora_campo = 0;
    for (const TipoDesc* t : fila)
        if (classe(t) == K::Struct) {
            if (testavel(t, nullptr, 0)) a_struct.push_back({t, nullptr});
            else ++fora_struct;
        }
    for (const CampoDesc* c : campos) {
        const K k = classe(c->tipo);
        std::vector<Alvo>* v = k == K::Fixo ? &a_fixo : k == K::Opcional ? &a_opc : k == K::Var ? &a_var : nullptr;
        if (!v) continue;
        if (testavel(c->tipo, c, 0)) v->push_back({c->tipo, c});
        else ++fora_campo;
    }
    const TipoDesc* var = reinterpret_cast<TipoDesc*>(at(kVariante));
    if (classe(var) == K::Variante && testavel(var, nullptr, 0)) a_variante.push_back({var, nullptr});

    std::printf("alvos: struct=%zu fixo=%zu opcional=%zu var=%zu variante=%zu | fora: struct=%ld campo=%ld\n",
                a_struct.size(), a_fixo.size(), a_opc.size(), a_var.size(), a_variante.size(), fora_struct,
                fora_campo);
    if (info) {
        std::printf("variante %s disc_off=0x%x\n", var->nome, var->disc_off);
        for (const CampoDesc* c = var->campos; c->nome; ++c)
            std::printf("  ramo %s tag=%d off=0x%x tipo=%s ext=%zu\n", c->nome, c->tag, c->offset,
                        c->tipo->nome, extensao(c->tipo, c));
        std::map<std::uint64_t, int> slots;
        for (auto& kv : g_slot_orig) ++slots[kv.second];
        for (auto& [f, n] : slots)
            std::printf("slot 0x%llx classes=%d nossa=%d\n", (unsigned long long)f, n, (int)g_nossas.count(f));
        return 0;
    }

    g_reg = static_cast<char*>(mmap(nullptr, kRegiao, PROT_READ | PROT_WRITE,
                                    MAP_PRIVATE | MAP_ANONYMOUS, -1, 0));
    if (g_reg == MAP_FAILED) return 2;
    Rng r0(seed ^ 0x5eed);
    g_ruido.resize(1 << 21);
    for (auto& b : g_ruido) b = static_cast<std::uint8_t>(r0.u());

    std::printf("N=%ld seed=%llu\n", N, (unsigned long long)seed);
    roda("struct:6f7e30", a_struct, N, seed * 11 + 1);
    roda("fixedarray:6f8090", a_fixo, N, seed * 11 + 2);
    roda("optional:6f82b0", a_opc, N, seed * 11 + 3);
    roda("vararray/cstring:6f8370", a_var, N, seed * 11 + 4);
    roda("variant:6f84f0", a_variante, N, seed * 11 + 5);

    const long NB = N / 4;
    borda("borda struct so sentinela", a_struct, NB, seed * 11 + 6,
          [](Rng&, Alvo& a, Caso&, CampoDesc&, unsigned char* tipo) {
              std::memcpy(tipo, a.tipo, 0x60);
              TipoDesc* t = reinterpret_cast<TipoDesc*>(tipo);
              t->n_campos = 1;
              a.tipo = t;
          });
    borda("borda fixedarray contagem", a_fixo, NB, seed * 11 + 7,
          [](Rng& r, Alvo& a, Caso& c, CampoDesc& d, unsigned char*) {
              d = *a.campo;
              // without flags&8 the original count_off is garbage (0): it would write over the
              // pointers of element 0 and crash the original itself
              if (!(d.flags & 8)) d.count_off = -16;
              d.flags |= 8;
              d.count_bits = static_cast<std::int16_t>(r.ate(2) ? 32 : r.ate(9));
              d.max_count = static_cast<std::int32_t>(r.ate(9)) - 1;
              if (r.ate(4) == 0 && c.buf.size() >= 4) {  // negative count
                  c.pos = 0;
                  c.buf[0] = static_cast<std::uint8_t>(0x01 | (r.u() & 0xff));
              }
              a.campo = &d;
          });
    borda("borda optional stream curto", a_opc, NB, seed * 11 + 8,
          [](Rng& r, Alvo&, Caso& c, CampoDesc&, unsigned char*) {
              c.buf.resize(std::min<std::size_t>(c.buf.size(), r.ate(3)));
              c.pos = r.ate(c.buf.size() * 8 + 9);
          });
    borda("borda var contagem 0/255/curto", a_var, NB, seed * 11 + 9,
          [](Rng& r, Alvo&, Caso& c, CampoDesc&, unsigned char*) {
              const std::uint64_t m = r.ate(3);
              if (m == 2) {
                  c.buf.resize(std::min<std::size_t>(c.buf.size(), r.ate(4)));
                  c.pos = r.ate(c.buf.size() * 8 + 9);
              } else if (!c.buf.empty()) {
                  c.pos = 0;
                  c.buf[0] = m ? 0xff : 0x00;
              }
          });
    g_sem_tag = true;
    borda("borda variante disc sem tag", a_variante, NB, seed * 11 + 10,
          [](Rng&, Alvo&, Caso&, CampoDesc&, unsigned char*) {});
    g_sem_tag = false;

    roda_vetores(N, seed);

    std::printf("chamadas pelas nossas (slot original: n):");
    for (auto& [f, n] : g_chamadas) std::printf(" %llx:%ld", (unsigned long long)f, n);
    std::printf("\nTOTAL: %ld casos, %ld diferencas\n", g_casos, g_difs);
    return g_difs ? 1 : 0;
}
