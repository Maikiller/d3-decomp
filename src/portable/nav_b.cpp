// Frente nav_b: ver include/d3priv/nav_b.hpp. Compilar com -ffp-contract=off.
// A ordem das operacoes em float e a ordem de leitura/escrita seguem o assembly.
#include "d3priv/nav_b.hpp"

#include "d3priv/rnd_b.hpp"   // rng_mwc (0x140189c10)
#include "d3priv/util_b.hpp"  // triangulo_interseccao (0x1408a3bb0)

#include <emmintrin.h>

#include <cfloat>
#include <cmath>
#include <cstddef>
#include <initializer_list>
#include <cstring>

namespace d3priv {
namespace {

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i32 = std::int32_t;
using i64 = std::int64_t;

template <class T>
T le(const void* p, i64 o = 0) noexcept {
    T v;
    std::memcpy(&v, static_cast<const char*>(p) + o, sizeof v);
    return v;
}
template <class T>
void gr(void* p, i64 o, T v) noexcept {
    std::memcpy(static_cast<char*>(p) + o, &v, sizeof v);
}
float F(const void* p, i64 o = 0) noexcept { return le<float>(p, o); }
void W(void* p, i64 o, float v) noexcept { gr<float>(p, o, v); }
u8* desl(void* p, i64 o) noexcept { return static_cast<u8*>(p) + o; }
const u8* desl(const void* p, i64 o) noexcept { return static_cast<const u8*>(p) + o; }

// minss / maxss: devolvem o 2o operando quando nao ordenado
float mins(float a, float b) noexcept { return a < b ? a : b; }
float maxs(float a, float b) noexcept { return a > b ? a : b; }

u32 hash33(const char* s) noexcept {
    u32 h = 0;
    for (; *s; s++) h = h * 33u + static_cast<u32>(static_cast<std::int32_t>(static_cast<signed char>(*s)));
    return h;
}

// floor por cvttss2si + "comiss 0; jae" (NaN decrementa o indefinido -> INT_MAX)
i32 celula_de(float v) noexcept {
    u32 t = static_cast<u32>(_mm_cvttss_si32(_mm_set_ss(v)));
    if (!(v >= 0.0f)) t -= 1u;
    return static_cast<i32>(t);
}
i32 limita(i32 v, i32 n) noexcept {
    if (v < 0) return 0;
    const i32 max = static_cast<i32>(static_cast<u32>(n) - 1u);
    return v > max ? max : v;
}
// floorf inline do compilador (mantem NaN / indefinido)
float piso(float v) noexcept {
    i32 t = _mm_cvttss_si32(_mm_set_ss(v));
    if (t == INT32_MIN) return v;
    const float tf = static_cast<float>(t);
    if (tf == v || std::isnan(v)) return v;
    u32 b;
    std::memcpy(&b, &v, 4);
    t -= static_cast<i32>(b >> 31);
    return static_cast<float>(t);
}

// 0x1408f4260: empurra o ponto para fora pela face mais proxima
i32 caixa_empurra(float* c, const float* mn, const float* mx) noexcept {
    const float x = c[0], y = c[1];
    const float x3 = F(mx, 0) - x, x2 = x - F(mn, 0);
    const float x5 = y - F(mn, 4), x6 = F(mx, 4) - y;
    if (mins(x3, x2) >= mins(x6, x5)) {
        if (x5 >= x6) {
            c[1] = F(mx, 4);
            return 4;
        }
        c[1] = F(mn, 4);
        return 3;
    }
    float novo = F(mn, 0);
    if (x2 >= x3) novo = F(mx, 0);
    c[0] = novo;
    return !(x3 > x2) ? 2 : 1;
}
// 0x1408f4340: ponto da caixa mais proximo de pt (x, y, raio)
i32 caixa_circulo(const float* pt, const float* mn, const float* mx, float* d2,
                  float* c) noexcept {
    float cx = F(mn, 0);
    if (F(pt, 0) >= cx) cx = mins(F(mx, 0), F(pt, 0));
    c[0] = cx;
    float cy = F(mn, 4);
    if (F(pt, 4) >= cy) cy = mins(F(mx, 4), F(pt, 4));
    c[1] = cy;
    const float dy = cy - F(pt, 4), dx = cx - F(pt, 0);
    const float r = F(pt, 8);
    const float d = dy * dy + dx * dx;
    *d2 = d;
    if (d > r * r) return 0;
    return caixa_empurra(c, mn, mx);
}

}  // namespace

// ---- lista de ids / blocos ----
void lista_ids_reinicia(void* o) noexcept {
    gr<u32>(o, 0x800, 0);
    gr<u32>(o, 0x1208, 0);
    gr<u32>(o, 0x1004, 0);
    for (i64 k = 0; k < 0x200; k++) {
        gr<u32>(o, k * 4, ~0u);
        gr<u32>(o, 0x804 + k * 4, ~0u);
    }
    for (i64 k = 0; k < 32; k++) {
        gr<u32>(o, 0x1008 + k * 16, ~0u);
        gr<u64>(o, 0x1010 + k * 16, 0);
    }
}
void lista_ids_preenche(void* o, const void* src) noexcept {
    lista_ids_reinicia(o);
    const u8* arr = le<const u8*>(src, 0x18);
    const i64 n = le<i32>(src, 0x20);
    for (i64 k = 0; k < n; k++) {
        const void* it = le<const void*>(arr, k * 8);
        const u32 flags = le<u32>(it, 0x10), val = le<u32>(it, 0x20);
        if ((flags >> 1) & 1) {
            const u64 ptr = le<u64>(it, 0x18);
            const i64 m = le<i32>(o, 0x1208);
            gr<u32>(o, 0x1208, static_cast<u32>(m) + 1u);
            gr<u32>(o, m * 16 + 0x1008, val);
            gr<u64>(o, m * 16 + 0x1010, ptr);
        } else {
            const i64 i = le<i32>(o, 0x800);
            gr<u32>(o, i * 4, val);
            gr<u32>(o, 0x800, le<u32>(o, 0x800) + 1u);
        }
    }
}
void campos_zera_8(void* o) noexcept {
    gr<u64>(o, 0x10, 0);
    gr<u32>(o, 0x80, 0);
    for (i64 k : {0x18, 0x20, 0x28, 0x48, 0x68, 0x70, 0x78}) gr<u64>(o, k, 0);
}

// ---- hash / mapas / busca ----
std::uint32_t hash_nome_54(std::int32_t i, const char* base) noexcept {
    return hash33(base + 8 + static_cast<i64>(i) * 0x54);
}
std::uint32_t hash_nome_94(std::int32_t i, const char* base) noexcept {
    if (i == -1) return 0;
    return hash33(base + 0x10 + static_cast<i64>(i) * 0x94);
}
std::uint32_t mapa_u32_busca(std::uint32_t chave, const void* mapa) noexcept {
    u32 h = 0x811c9dc5u;
    for (int k = 0; k < 32; k += 8) h = (h ^ ((chave >> k) & 0xff)) * 0x1000193u;
    const u64 idx = h & le<u32>(mapa, 0);
    const u8* baldes = le<const u8*>(mapa, 0x10);
    for (const u8* no = le<const u8*>(baldes, static_cast<i64>(idx) * 8); no; no = le<const u8*>(no, 0))
        if (le<u32>(no, 8) == chave) return le<u32>(no, 0xc);
    return 0;
}
namespace {
i32 acha(const void* obj, i64 n_off, i64 arr_off, i64 passo, i32 id) noexcept {
    const i32 n = le<i32>(obj, n_off);
    if (n <= 0) return -1;
    const u8* p = le<const u8*>(obj, arr_off) + 0x10;
    for (i32 k = 0; k < n; k++, p += passo)
        if (le<i32>(p, 0) == id) return k;
    return -1;
}
}  // namespace
std::int32_t indice_por_id_18(const void* obj, std::int32_t id) noexcept {
    return id < 0 ? -1 : acha(obj, 0x14, 0x60, 0x18, id);
}
std::int32_t contem_id_18(const void* obj, std::int32_t id) noexcept {
    if (id == -1) return 0;
    if (id == -3) return 1;
    return acha(obj, 0x14, 0x60, 0x18, id) >= 0 ? 1 : 0;
}
std::int32_t indice_por_id_b0(const void* obj, std::int32_t id) noexcept {
    return id < 0 ? -1 : acha(obj, 0x10, 0x50, 0xb0, id);
}
std::int32_t mapeia_6a8(std::int32_t v) noexcept {
    return v == 6 ? 1 : v == 7 ? 2 : v == 8 ? 3 : 0;
}
std::uint32_t mapeia_codigo_14(std::uint32_t v) noexcept {
    static constexpr u32 t[14] = {0x24001, 0x300e0, 0x4411, 0x4011, 0x4011,  0x4011, 0x15d71,
                                  0x5d31,  0,       0x4b09, 0x5c0d, 0xdd0d,  0xdd25, 0xdd25};
    return v > 13 ? 0 : t[v];
}

// ---- inicializadores ----
void inicia_bloco_1060(void* p) noexcept {
    std::memset(p, 0, 0x1060);
    u8* e = desl(p, 0x20);
    for (int k = 0; k < 100; k++, e += 0x28) {
        gr<u32>(e, 0, 1);
        gr<u64>(e, 0xc, 0);
        gr<u32>(e, 0x14, 0);
        gr<u64>(e, 0x20, 0);
        gr<u64>(e, 4, ~0ull);
        gr<u32>(e, 0x18, ~0u);
        gr<u32>(e, 0x1c, ~0u);
    }
}
void inicia_bloco_120(void* p) noexcept {
    std::memset(p, 0, 0x120);
    gr<u32>(p, 0x20, ~0u);
    gr<u64>(p, 0x50, 0);
    gr<u32>(p, 0x5c, 0);
    gr<u32>(p, 0x2c, 0);
}
void inicia_bloco_548(void* p) noexcept {
    std::memset(p, 0, 0x548);
    for (i64 k : {0x10, 0x18, 0x20, 0x38, 0x2ac, 0x2b8, 0x2c4}) gr<u32>(p, k, ~0u);
    gr<u32>(p, 0x2b0, 5);
    gr<u32>(p, 0x2bc, 4);
    gr<u32>(p, 0x2c8, 2);
    gr<u64>(p, 0x2d8, ~0ull);
    for (i64 k = 0x2e4; k <= 0x314; k += 8) gr<u32>(p, k, ~0u);
    for (i64 k : {0x39c, 0x3a4, 0x3d0}) gr<u64>(p, k, ~0ull);
    gr<u32>(p, 0x3ac, ~0u);
    for (i64 k = 0x3dc; k <= 0x424; k += 8) gr<u64>(p, k, ~0ull);
    for (i64 k = 0x430; k <= 0x450; k += 8) gr<u64>(p, k, ~0ull);
    gr<u32>(p, 0x464, ~0u);
    gr<u64>(p, 0x3c0, 1);
    gr<u32>(p, 0x3c8, 1);
    gr<u32>(p, 0x3cc, 1);
}
void inicia_bloco_20a(void* p) noexcept { std::memset(p, 0, 0x20); }
void inicia_bloco_74(void* p) noexcept {
    std::memset(p, 0, 0x74);
    for (i64 k : {0x14, 0xc, 0x40, 0x54, 0x48}) gr<u64>(p, k, ~0ull);
    for (i64 k : {0x5c, 0x50, 0x38, 0x6c}) gr<u32>(p, k, ~0u);
    gr<u64>(p, 0x20, 1);
    gr<u32>(p, 0x70, 1);
}
void inicia_bloco_20b(void* p) noexcept {
    std::memset(p, 0, 0x20);
    gr<u32>(p, 0xc, ~0u);
}
void inicia_bloco_38(void* p) noexcept {
    std::memset(p, 0, 0x38);
    gr<u32>(p, 0x14, ~0u);
}
void zera_campo_190(void* obj) noexcept {
    for (i32 k = 0; k < le<i32>(obj, 0x20); k++)
        gr<u64>(le<u8*>(obj, 0x28), static_cast<i64>(k) * 0x198 + 0x190, 0);
}
void inicia_registro_90(void* p) noexcept {
    gr<u64>(p, 0x10, 0);
    gr<u32>(p, 0x20, 0);
    gr<u64>(p, 0x18, 0);
    gr<u32>(p, 0x24, ~0u);
    gr<u16>(p, 0x30, 0);
    gr<u64>(p, 0x28, 0);
    gr<u64>(p, 0x34, 0);
    gr<u32>(p, 0x3c, 0);
    gr<u32>(p, 0x80, 0);
    gr<u64>(p, 0x84, 0x29a);
    gr<u32>(p, 0x8c, 0);
}

// ---- vetores de 0x78 ----
void zera_elementos_78(void* ini, void* fim) noexcept {
    for (u8* p = static_cast<u8*>(ini); p != fim; p += 0x78) std::memset(p, 0, 0x78);
}
void* copia_elementos_78(const void* ini, const void* fim, void* dst) noexcept {
    const i64 n = (static_cast<const u8*>(fim) - static_cast<const u8*>(ini)) / 0x78;
    if (n == 0) return dst;
    const u64 bytes = static_cast<u64>(n) * 0x78;
    std::memmove(dst, ini, bytes);
    return desl(dst, static_cast<i64>(bytes));
}
void* coleta_campo_68(void* out, const void* ini, const void* fim, std::uint64_t** pit) noexcept {
    if (ini != fim) {
        u64* d = *pit;
        const u8* p = static_cast<const u8*>(ini);
        do {
            if (le<u32>(p, 0x48) != 0) gr<u64>(d, 0, le<u64>(p, 0x68));
            *pit = *pit + 1;
            p += 0x78;
            d = *pit;
        } while (p != fim);
    }
    gr<std::uint64_t**>(out, 0, pit);
    return out;
}

// ---- tabelas ----
const std::uint8_t* tabela_busca_34(std::int32_t chave, const std::uint8_t* tab) noexcept {
    for (int k = 0; k < 19; k++)
        if (le<i32>(tab, k * 0x34) == chave) return tab + k * 0x34 + 4;
    return tab + 4;
}
const std::uint8_t* tabela_busca_28(std::int32_t chave, const std::uint8_t* tab) noexcept {
    for (int k = 0; k < 6; k++)
        if (le<i32>(tab, k * 0x28) == chave) return tab + k * 0x28 + 4;
    return nullptr;
}
std::int32_t tabela_par_contem(std::uint32_t chave, const std::uint8_t* tab) noexcept {
    for (int k = 0; k < 19; k++)
        if (le<u32>(tab, k * 8 + 4) == chave || le<u32>(tab, k * 8) == chave) return 1;
    return 0;
}
namespace {
const u8* acha40(const u8* tab, i32 chave) noexcept {
    for (int k = 0; k < 453; k++)
        if (le<i32>(tab, k * 0x40) == chave) return tab + k * 0x40;
    return nullptr;
}
}  // namespace
void tabela_40_campo_3c(std::int32_t chave, std::int32_t* out, const std::uint8_t* tab) noexcept {
    const u8* e = acha40(tab, chave);
    *out = e ? le<i32>(e, 0x3c) : -1;
}
std::uint64_t tabela_40_campo_18(std::int32_t chave, const std::uint8_t* tab,
                                 std::uint64_t padrao) noexcept {
    const u8* e = acha40(tab, chave);
    return e ? le<u64>(e, 0x18) : padrao;
}
void tabela_40_par_34(std::int32_t chave, std::int32_t* a, std::int32_t* b,
                      const std::uint8_t* tab) noexcept {
    const u8* e = acha40(tab, chave);
    if (!e) {
        *a = -1;
        *b = -1;
        return;
    }
    *a = le<i32>(e, 0x34);
    *b = le<i32>(e, 0x38);
}

std::int32_t sorteio_ponderado(const void* obj, std::uint32_t* rng) noexcept {
    const i32 n = le<i32>(obj, 0x20);
    u32 total = 0;
    for (i32 k = 0; k < n; k++)
        total += le<u32>(le<const u8*>(obj, 0x28), static_cast<i64>(k) * 0x198 + 0x64);
    if (total == 0) return 0;
    const u32 x = rng_mwc(rng);
    const u32 r = (total & (total - 1)) ? x % total : x & (total - 1);
    u32 ac = 0;
    for (i32 k = 0; k < le<i32>(obj, 0x20); k++) {
        ac += le<u32>(le<const u8*>(obj, 0x28), static_cast<i64>(k) * 0x198 + 0x64);
        if (r < ac) return k;
    }
    return -1;
}

// ---- regioes / arvore ----
const void* regiao_no_ponto(const void* cont, const float* p) noexcept {
    const u32 n = le<u32>(cont, 0x78);
    for (u32 k = 0; k < n; k++) {
        const u8* r = le<const u8*>(cont, 0x80 + static_cast<i64>(k) * 8);
        const float x = F(p, 0);
        if (!(x >= F(r, 0x18)) || x > F(r, 0x20)) continue;
        const float y = F(p, 4);
        if (!(y >= F(r, 0x1c))) continue;
        if (!(y > F(r, 0x24))) return r;
    }
    return nullptr;
}
std::uint32_t regioes_que_contem(const void* cont, const float* mx, const float* mn,
                                 const void** out) noexcept {
    u32 achou = 0;
    for (u32 k = 0; k < le<u32>(cont, 0x78); k++) {
        const u8* r = le<const u8*>(cont, 0x80 + static_cast<i64>(k) * 8);
        if (!(F(mn, 0) >= F(r, 0x18))) continue;
        if (!(F(r, 0x20) >= F(mx, 0))) continue;
        if (F(r, 0x1c) > F(mn, 4)) continue;
        if (!(F(r, 0x24) >= F(mx, 4))) continue;
        gr<const u8*>(out, static_cast<i64>(achou) * 8, r);
        achou++;
    }
    return achou;
}
void no_muda_pai(void* no, void* pai) noexcept {
    u8* velho = le<u8*>(no, 0x70);
    if (velho == pai) return;
    if (velho) {
        const u32 n = le<u32>(velho, 0x78);
        for (u32 k = 0; k < n; k++) {
            if (le<void*>(velho, 0x80 + static_cast<i64>(k) * 8) != no) continue;
            const u64 ult = le<u64>(velho, 0x80 + static_cast<i64>(n - 1) * 8);
            gr<u64>(velho, 0x80 + static_cast<i64>(k) * 8, ult);
            u8* v = le<u8*>(no, 0x70);
            gr<u32>(v, 0x78, le<u32>(v, 0x78) - 1u);
            break;
        }
    }
    if (pai) {
        const u32 n = le<u32>(pai, 0x78);
        gr<void*>(pai, 0x80 + static_cast<i64>(n) * 8, no);
        gr<u32>(pai, 0x78, le<u32>(pai, 0x78) + 1u);
    }
    gr<void*>(no, 0x70, pai);
}
void no_desmonta(void* no) noexcept {
    while (le<u32>(no, 0x78) > 0) no_muda_pai(le<void*>(no, 0x80), nullptr);
    no_muda_pai(no, nullptr);
}

// ---- navegacao / raios ----
std::int32_t caixa_mais_proxima(const void* obj, const std::uint32_t* mascara,
                                std::uint32_t palavras, std::uint32_t total, const float* pt,
                                float* dist, std::uint32_t* quem, float* ponto) noexcept {
    const u8* dados = le<const u8*>(obj, 0x58);
    float melhor = FLT_MAX, d2 = 0.0f, c[2] = {0.0f, 0.0f};
    i32 ret = 0;
    u32 vistos = 0, base = 0;
    if (palavras == 0) return 0;
    for (u32 w = 0;;) {
        u32 bits = le<u32>(mascara, static_cast<i64>(w) * 4);
        u32 bit = 1, idx = base;
        while (bits) {
            if (bits & bit) {
                const u8* e = le<const u8*>(dados, 8) + (static_cast<u64>(idx) << 5);
                const i32 r = caixa_circulo(pt, reinterpret_cast<const float*>(e),
                                            reinterpret_cast<const float*>(e + 0xc), &d2, c);
                if (r != 0 && !(d2 >= melhor)) {
                    ret = r;
                    const u32 id = le<u32>(obj, 4);
                    melhor = d2;
                    const float cx = c[0], cy = c[1];
                    quem[0] = id;
                    quem[1] = idx;
                    W(ponto, 0, cx);
                    W(ponto, 4, cy);
                }
                vistos++;
                bits &= ~bit;
            }
            bit += bit;
            idx++;
        }
        if (vistos == total) break;
        base += 0x20;
        if (!(++w < palavras)) break;
    }
    if (melhor >= FLT_MAX) return 0;
    W(dist, 0, melhor);
    return ret;
}

void celula_marca_triangulos(const void* grade, const void* celula, std::uint16_t inclui,
                             std::uint16_t exclui, std::uint32_t flags, std::uint32_t* bitmap,
                             std::int32_t* total, std::int32_t* especial) noexcept {
    if (le<u8>(celula, 0) & 0x20) *especial = 1;
    const u16 a = le<u16>(celula, 0);
    if ((a & inclui) && !(a & exclui)) return;
    const u8* tris = le<const u8*>(grade, 0x60) + static_cast<u64>(le<u16>(celula, 4)) * 4;
    for (u16 k = 0; k < le<u16>(celula, 2); k++) {
        const u8* e = tris + static_cast<u64>(k) * 4;
        if (flags & 0x10) {
            if (!(le<u16>(e, 0) & exclui)) continue;
        } else if ((le<u16>(e, 0) & inclui) && !(le<u16>(e, 0) & exclui)) {
            continue;
        }
        const u32 i = le<u16>(e, 2);
        u32* p = bitmap + (i >> 5);
        *p |= 1u << (i & 31);
        *total = static_cast<i32>(static_cast<u32>(*total) + 1u);
    }
}

void grade_coleta_triangulos(const void* obj, const float* mn, const float* mx,
                             std::uint16_t inclui, std::uint16_t exclui, std::uint32_t flags,
                             std::uint32_t* bitmap, std::int32_t* total,
                             std::int32_t* especial) noexcept {
    *total = 0;
    const u8* g = le<const u8*>(obj, 0x58);
    const float esc = F(g, 0x34);
    const i32 w = le<i32>(g, 0x3c), h = le<i32>(g, 0x40);
    const i32 x0 = limita(celula_de(esc * F(mn, 0)), w);
    const i32 y0 = limita(celula_de(esc * F(mn, 4)), h);
    const i32 x1 = limita(celula_de(esc * F(mx, 0)), w);
    const i32 y1 = limita(celula_de(esc * F(mx, 4)), h);
    *especial = 0;
    for (i32 y = y0; y <= y1; y++) {
        const i32 idx = static_cast<i32>(static_cast<u32>(y) * static_cast<u32>(le<i32>(g, 0x3c)) +
                                         static_cast<u32>(x0));
        const u8* cel = le<const u8*>(g, 0x48) + static_cast<i64>(idx) * 6;
        for (i32 x = x0; x <= x1; x++, cel += 6)
            celula_marca_triangulos(g, cel, inclui, exclui, flags, bitmap, total, especial);
    }
}

void busca_inicia_no(void* out, const std::uint64_t* id, const std::uint32_t* pt) noexcept {
    gr<u64>(out, 0, 1);
    gr<u32>(out, 0x20, le<u32>(pt, 0));
    gr<u32>(out, 0x24, le<u32>(pt, 4));
    gr<u64>(out, 0x28, le<u64>(id, 0));
    gr<u64>(out, 0x18, le<u64>(id, 0));
    gr<u32>(out, 0x10, le<u32>(pt, 0));
    gr<u32>(out, 0x14, le<u32>(pt, 4));
    gr<u64>(out, 8, 0x3f800000);
}
void busca_inicia_vazio(void* out, const std::uint32_t* pt) noexcept {
    gr<u32>(out, 0, 0);
    gr<u32>(out, 0x20, le<u32>(pt, 0));
    gr<u32>(out, 0x24, le<u32>(pt, 4));
    gr<u64>(out, 0x28, ~0ull);
    gr<u64>(out, 0x18, ~0ull);
    gr<u64>(out, 4, 0x3f800000);
    gr<u64>(out, 0xc, 0);
    gr<u32>(out, 0x14, 0);
}

float altura_celula(const void* grade, std::int32_t x, std::int32_t y) noexcept {
    const i32 w = le<i32>(grade, 0);
    x = limita(x, w);
    y = y < 0 ? 0 : limita(y, le<i32>(grade, 4));
    const i32 idx = static_cast<i32>(static_cast<u32>(w) * static_cast<u32>(y) + static_cast<u32>(x));
    return F(le<const u8*>(grade, 0x20), static_cast<i64>(idx) * 8);
}

std::int32_t raio_terreno(const float* a, const float* b, const void* mapa, std::uint16_t inclui,
                          std::uint16_t exclui, std::uint32_t ignora, float* out) noexcept {
    const u8* hm = le<const u8*>(mapa, 0x60);
    const u8* cels = le<const u8*>(hm, 0x60);
    const u8* grade = hm + 0x40;
    const float ox = F(a, 0), oy = F(a, 4), oz = F(a, 8);
    const float ex = F(b, 0), ey = F(b, 4);
    const float dz = F(b, 8) - oz, dx = ex - ox, dy = ey - oy;
    const float sx = ox * 0.4f, sy = oy * 0.4f;
    i32 x = celula_de(sx);
    i32 y = celula_de(sy);
    const i32 x1 = celula_de(ex * 0.4f), y1 = celula_de(ey * 0.4f);
    const i32 px = !(ox >= ex) ? 1 : (!(ox > ex) ? 0 : -1);
    const i32 py = !(oy >= ey) ? 1 : (!(oy > ey) ? 0 : -1);
    const float adx = std::fabs(dx), ady = std::fabs(dy);
    const float cx = piso(sx) * 2.5f, cy = piso(sy) * 2.5f;
    float tx = 1.0f, ty = 1.0f;
    if (adx > 1e-6f) tx = (ox > ex ? ox - cx : (cx + 2.5f) - ox) / adx;
    if (ady > 1e-6f) ty = (oy > ey ? oy - cy : (cy + 2.5f) - oy) / ady;
    const float tdx = adx > 1e-6f ? 2.5f / adx : 0.0f;
    const float tdy = ady > 1e-6f ? 2.5f / ady : 0.0f;

    u32 idx = static_cast<u32>(y) * static_cast<u32>(le<i32>(grade, 0)) + static_cast<u32>(x);
    float ant_x = 0.0f, ant_y = 0.0f;
    for (;;) {
        bool testa = x >= 0 && x < le<i32>(grade, 0) && y >= 0 && y < le<i32>(hm, 0x44);
        if (testa) {
            const u32 f = le<u32>(cels, static_cast<i64>(static_cast<i32>(idx)) * 8 + 4);
            if (f & 0x20) testa = false;
            else if (!((f & inclui) && !(f & exclui)) && ignora == 0) {
                const float t = maxs(ant_y, ant_x);
                W(out, 0, dx * t + F(a, 0));
                W(out, 4, dy * t + F(a, 4));
                W(out, 8, dz * t + F(a, 8));
                return 1;
            }
        }
        if (testa) {
            const float t0 = maxs(maxs(ant_y, ant_x), 0.0f);
            const float t1 = mins(mins(ty, tx), 1.0f);
            float p0[3] = {dx * t0 + F(a, 0), dy * t0 + F(a, 4), dz * t0 + F(a, 8)};
            float p1[3] = {dx * t1 + F(a, 0), dy * t1 + F(a, 4), dz * t1 + F(a, 8)};
            float va[3] = {0.0f, 0.0f, 0.0f}, vb[3] = {2.5f, 0.0f, 0.0f};
            float vc[3] = {2.5f, 2.5f, 0.0f}, vd[3] = {0.0f, 2.5f, 0.0f};
            va[2] = altura_celula(grade, x, y);
            vb[2] = altura_celula(grade, x + 1, y);
            vd[2] = altura_celula(grade, x, y + 1);
            vc[2] = altura_celula(grade, x + 1, y + 1);
            const float m = maxs(maxs(maxs(vb[2], va[2]), vd[2]), vc[2]);
            if (!(p0[2] > m && p1[2] > m)) {
                const float bx = static_cast<float>(x) * 2.5f, by = static_cast<float>(y) * 2.5f;
                p0[0] -= bx;
                p1[0] -= bx;
                p0[1] -= by;
                p1[1] -= by;
                float ta, tb, h1[3], h2[3];
                const i32 r1 = triangulo_interseccao(p0, p1, va, vc, vd, &ta, h1);
                const i32 r2 = triangulo_interseccao(p0, p1, va, vb, vc, &tb, h2);
                if (r1 || r2) {
                    const float* h = h1;
                    if (!r1 || (r2 && !(tb >= ta))) h = h2;
                    const float hx = h[0], hy = h[1], hz = h[2];
                    W(out, 0, bx + hx);
                    W(out, 4, by + hy);
                    W(out, 8, hz);
                    return 1;
                }
            }
        }
        if (tx > ty) {
            if (y == y1) return 0;
            idx += static_cast<u32>(py) * static_cast<u32>(le<i32>(grade, 0));
            y += py;
            ant_y = ty;
            ty += tdy;
        } else {
            if (x == x1) return 0;
            x += px;
            ant_x = tx;
            idx += static_cast<u32>(px);
            tx += tdx;
        }
    }
}

}  // namespace d3priv
