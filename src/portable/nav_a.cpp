// Frente nav_a: 0x830000-0x85ffff. Ver include/d3priv/nav_a.hpp.
#include "d3priv/nav_a.hpp"

#include <cmath>
#include <cstddef>
#include <initializer_list>
#include <cstring>

#include "d3priv/mov_b.hpp"   // raio_triangulo_ponto (eaece0)
#include "d3priv/rnd_b.hpp"   // fnv1a_u32 (175420)
#include "d3priv/txt_d.hpp"   // view_compara (175c80)

namespace d3priv {
namespace {

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i32 = std::int32_t;
using i64 = std::int64_t;

template <class T>
T le(const void* p, std::size_t o) {
    T v;
    std::memcpy(&v, static_cast<const u8*>(p) + o, sizeof v);
    return v;
}
template <class T>
void gr(void* p, std::size_t o, T v) {
    std::memcpy(static_cast<u8*>(p) + o, &v, sizeof v);
}
void q(void* p, std::size_t o, u64 v) { gr(p, o, v); }
void d(void* p, std::size_t o, u32 v) { gr(p, o, v); }
u8* at(void* p, std::size_t o) { return static_cast<u8*>(p) + o; }

void* lista_inicia(void* obj, u32 bloco) {
    q(obj, 0, 0);
    q(obj, 8, 0);
    d(obj, 0x10, 0);
    q(obj, 0x18, 0);
    u8* a = at(obj, 0x20);
    d(a, 4, 0xa);
    d(a, 0, bloco);
    d(a, 8, 0);
    q(a, 0x10, 0);
    d(a, 0x18, 0x20200);
    q(a, 0x20, 0);
    d(a, 0x28, 0x600df00d);
    q(obj, 0x18, reinterpret_cast<u64>(a));
    d(obj, 0x50, 1);
    return obj;
}

}  // namespace

std::int32_t vetor_u32_contem(const void* obj, u32 v) noexcept {
    const u64 n = le<u64>(obj, 0x10);
    if (!n) return 0;
    const u8* p = le<const u8*>(obj, 8);
    for (u64 i = 0; i < n; i = static_cast<u32>(i + 1))
        if (le<u32>(p, i * 4) == v) return 1;
    return 0;
}

void slot20_reinicia(void* p) noexcept {
    std::memset(p, 0, 0x20);
    d(p, 0, 0);
    d(p, 4, ~0u);
    q(p, 0xc, ~0ull);
    q(p, 0x14, ~0ull);
    d(p, 0x1c, ~0u);
}

void slot58_reinicia(void* p) noexcept {
    slot20_reinicia(p);
    for (int o = 0x20; o <= 0x54; o += 4)
        if (le<u32>(p, o) != ~0u) d(p, o, ~0u);
}

void slot58_inicia(void* p) noexcept {
    slot20_reinicia(p);
    for (int o = 0x20; o <= 0x50; o += 8) q(p, o, ~0ull);
}

void slots20_x4_reinicia(void* p) noexcept {
    for (int i = 0; i < 4; i++) slot20_reinicia(at(p, i * 0x20));
    q(p, 0x80, 0);
}

void slots58_x4_reinicia(void* p) noexcept {
    for (int i = 0; i < 4; i++) slot58_reinicia(at(p, i * 0x58));
    q(p, 0x160, 0);
}

void* lista_inicia_48(void* obj) noexcept { return lista_inicia(obj, 0x48); }
void* lista_inicia_28(void* obj) noexcept { return lista_inicia(obj, 0x28); }

void* cinco_alocadores_inicia(void* obj) noexcept {
    static const struct { u32 base, bloco; } t[5] = {
        {0, 0x28}, {0x30, 0x178}, {0x60, 0x18}, {0x90, 0x118}, {0xc0, 0x40}};
    for (const auto& c : t) {
        u8* a = at(obj, c.base);
        d(a, 0, c.bloco);
        q(a, 4, 0x80);
        q(a, 0x10, 0);
        d(a, 0x18, 0x20200);
        q(a, 0x20, 0);
        d(a, 0x28, 0x600df00d);
    }
    return obj;
}

void* objeto_c4180_inicia(void* obj) noexcept {
    q(obj, 0, 0x1410c4180ull);
    for (int b : {0x18, 0x40}) {
        q(obj, b, 0);
        q(obj, b + 8, 0);
        d(obj, b + 0x10, 0);
        q(obj, b + 0x18, 0);
        d(obj, b + 0x20, 1);
    }
    q(obj, 0x10, 0);
    q(obj, 0x68, ~0ull);
    std::memset(at(obj, 0x70), 0, 0xdc);
    d(obj, 8, 0);
    return obj;
}

void bloco28_inicia(void* obj) noexcept {
    std::memset(obj, 0, 0x28);
    q(obj, 0xc, 0);
    q(obj, 0x18, 0);
    d(obj, 0x14, 0);
}

void blocoC8_inicia(void* obj) noexcept {
    std::memset(obj, 0, 0xc8);
    q(obj, 0xc, 0);
    u8* a = at(obj, 0x18);  // 8f51a0
    d(a, 0x1c, 0x20201);
    q(a, 0, 0);
    d(a, 8, 0);
    q(a, 0x10, 0);
    d(a, 0x18, 0);
    q(a, 0x20, 0);
    d(a, 0x28, 0x600df00d);
    q(obj, 0x50, 0);
    u8* c = at(obj, 0x58);
    q(c, 0, 0);
    u8* r = c + 0x10;
    q(r, 0, 0);
    q(r, 0x10, 0);
    q(r, 0, 0);
    d(r, 8, 0);
    d(r, 0xc, 0x20201);
    q(r, 0x10, 0);
    d(r, 0x18, 0x600df00d);
    q(c, 0, 0);
    d(c, 8, 0);
    d(c, 0x30, 1);
    d(obj, 0xa8, 0);
    d(obj, 0xac, ~0u);
    d(obj, 0xb0, 0);
}

void bloco1e0_inicia(void* obj) noexcept {
    std::memset(obj, 0, 0x1e0);
    d(obj, 0xc, ~0u);
}

void* trio_inicia(void* p) noexcept {
    gr<u8>(p, 4, 1);
    d(p, 0, 0);
    d(p, 8, 0);
    return p;
}

void bloco88_inicia(void* obj) noexcept {
    std::memset(obj, 0, 0x88);
    for (int o : {0x10, 0x18, 0x70, 0x78}) q(obj, o, ~0ull);
    d(obj, 0x3c, 7);
    d(obj, 0x4c, 7);
    d(obj, 0x40, ~0u);
    d(obj, 0x60, ~0u);
}

void* copia_registro_dc(void* dst, const void* src) noexcept {
    auto passo = [&](std::size_t o, std::size_t n) {
        u8 tmp[16];
        std::memcpy(tmp, static_cast<const u8*>(src) + o, n);
        std::memcpy(at(dst, o), tmp, n);
    };
    passo(0, 4);
    passo(4, 8);
    for (std::size_t o = 0xc; o <= 0x58; o += 4) passo(o, 4);
    passo(0x5c, 16);
    passo(0x6c, 16);
    passo(0x7c, 8);
    for (std::size_t o = 0x84; o <= 0xd8; o += 4) passo(o, 4);
    return dst;
}

void lista_grava_dono(void* lista, u64 v) noexcept {
    u8* prox = le<u8*>(lista, 0);
    u8* cur;
    do {
        cur = prox;
        prox = le<u8*>(cur, 0x40);
        q(cur, 0x28, v);
    } while (cur != le<u8*>(lista, 8));
}

const u8* acha_por_nome(const u8* ini, const u8* fim, const void* chave) noexcept {
    for (; ini != fim; ini += 0x28) {
        // 208c30: compara(item, 0, item.len, chave.ptr, chave.len) == 0
        if (view_compara(le<const char*>(ini, 0), le<u64>(ini, 8), 0, le<u64>(ini, 8),
                                le<const char*>(chave, 0), le<u64>(chave, 8)) == 0)
            break;
    }
    return ini;
}

const void* acha_por_chave_e_id(const void* obj, u64 chave, i32 id) noexcept {
    const i32 n = le<i32>(obj, 0x20);
    for (i32 i = 0; i < n; i++) {
        const u8* item = le<const u8*>(le<const u8*>(obj, 0x18), static_cast<std::size_t>(i) * 8);
        if (le<u64>(item, 0x18) == chave && le<i32>(item, 0x30) == id) return item;
    }
    return nullptr;
}

u8 todos_bits_ligados(const i32* ini, const i32* fim, const u32* bits) noexcept {
    for (; ini != fim; ++ini) {
        const u32 v = static_cast<u32>(*ini);
        if (!((bits[v >> 5] >> (v & 31)) & 1u)) return 0;
    }
    return 1;
}

i32 grade_indice(const i32* dims, i32 x, i32 y) noexcept {
    if (x < 0 || y < 0 || x >= dims[0] || y >= dims[1]) return -1;
    return static_cast<i32>(static_cast<u32>(dims[0]) * static_cast<u32>(y) + static_cast<u32>(x));
}

void divide_por(const i32* n, i32 v, i32* resto, i32* quoc) noexcept {
    *resto = v % *n;
    *quoc = v / *n;
}

void celula_ret(const float* p, float* out) noexcept {
    gr(out, 0, le<u32>(p, 0));
    out[1] = p[1] + 2.5f;
    out[2] = p[0] + 2.5f;
    gr(out, 12, le<u32>(p, 4));
}

i32 celula_contem(const float* celula, const float* ponto) noexcept {
    float r[4];
    celula_ret(celula, r);
    const float x = ponto[0], y = ponto[1];
    if (!(x >= r[0] - 0.01f)) return 0;
    if (!(y >= r[3] - 0.01f)) return 0;
    if (x > r[2] + 0.01f) return 0;
    return !(y > r[1] + 0.01f);
}

void celula_prende(const float* celula, float* ponto) noexcept {
    float r[4];
    celula_ret(celula, r);
    float x = ponto[0];
    float nx = r[0];
    if (x >= r[0]) nx = r[2] < x ? r[2] : x;  // minss(r2, x)
    const float y = ponto[1];
    ponto[0] = nx;
    float ny = r[3];
    if (y >= r[3]) ny = r[1] < y ? r[1] : y;
    ponto[1] = ny;
    gr(ponto, 8, le<u32>(celula, 8));
}

int raio_quad(const float* quad, const float* raio, float* t, float* ponto) noexcept {
    float a[9];
    std::memcpy(a, quad, sizeof a);
    if (raio_triangulo_ponto(raio, a, t, ponto)) return 1;
    float b[9];
    std::memcpy(b, quad, 12);
    std::memcpy(b + 3, quad + 6, 16);
    std::memcpy(b + 7, quad + 10, 8);
    return raio_triangulo_ponto(raio, b, t, ponto) != 0;
}

u8 difere_mais_de_8(float a, float b) noexcept { return std::fabs(a - b) > 8.0f; }

void vec3_sub(const float* a, const float* b, float* out) noexcept {
    const float x = b[0] - a[0], y = b[1] - a[1], z = b[2] - a[2];
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

i32 relacao_tipos(i32 a, i32 b) noexcept {
    const u32 ua = static_cast<u32>(a), ub = static_cast<u32>(b);
    if (a == b || a == 0 || b == 0 || a == 1 || b == 1) return 0;
    if (a == 0xe && ub - 0xa <= 3) return 0;
    if (b == 0xe && ua - 0xa <= 3) return 0;
    if (ua - 0xf <= 7 && ub - 2 <= 7) return 0;
    if (ua - 2 <= 7 && ub - 0xf <= 7) return 0;
    return 1;
}

i32 pode_interagir(const u8* a, const u8* b) noexcept {
    if (!b[5]) return 0;
    const u32 m = le<u32>(b, 0xc) & le<u32>(a, 0);
    if (!m) return 0;
    const u32 filtro = (~le<u32>(a, 8) & 1u) * 2u - 0x10bu;
    if (m & filtro) return 1;
    // 7cf270 devolve (relacao == 0); a original devolve 1 quando isso é 0.
    return relacao_tipos(a[4], b[4]) != 0;
}

i32 codigo_de_flags(const u8* obj) noexcept {
    const u32 f = le<u32>(obj, 0x2d8);
    if (f & 8) return 0;
    if (f & 0x80) return 6;
    const u32 g = le<u32>(obj, 0x2cc);
    if (g & 0x800) return 0x10;
    if (g & 0x400) return 2;
    if (g & 2) return 0xc;
    return (g & 4) ? 3 : 4;
}

i32 i32_negativo(const i32* p) noexcept { return *p < 0; }

i32 par_id_igual(const i32* a, const i32* b) noexcept {
    return a[0] != -1 && a[0] == b[0] && a[1] == b[1];
}

u32 bits_3_4(u32 v) noexcept { return (v >> 3) & 3; }

u32 campo_por_indice(const u8* obj, i32 which) noexcept {
    if (static_cast<u32>(which) > 4) return 0;
    return le<u32>(obj, 0x14 + 4 * static_cast<std::size_t>(which));
}

i32 tipo_1a_1d(i32 v) noexcept { return static_cast<u32>(v) - 0x1au <= 3; }
i32 menor_que_30(u32 v) noexcept { return v < 0x1e; }
i32 categoria_tipo(i32 v) noexcept {
    if (tipo_1a_1d(v)) return 2;
    return menor_que_30(static_cast<u32>(v)) != 0;
}

u8 id_valido(u64 v) noexcept {
    if (v - 2 <= 0xa) return v != 9;
    return v - 0x29 <= 0x29;
}
u8 em_1_4_5_8_9(u32 v) noexcept { return v == 1 || v == 4 || v == 5 || v == 8 || v == 9; }
u8 em_0_1_2_3(u32 v) noexcept { return v <= 3; }

u8 chave12_igual(const void* a, const void* b) noexcept {
    return le<u64>(a, 0) == le<u64>(b, 0) && le<u32>(a, 8) == le<u32>(b, 8);
}
u8 chave16_igual(const void* a, const void* b) noexcept {
    return chave12_igual(a, b) && le<u32>(a, 0xc) == le<u32>(b, 0xc);
}

u8 ordem_prioridade(const void* a, const void* b) noexcept {
    const u64 x = le<u64>(a, 0x20), y = le<u64>(b, 0x20);
    if (x != y) return x > y;
    return le<u64>(a, 0x28) < le<u64>(b, 0x28);
}

i32 campo_c_igual(const void* a, const void* b) noexcept {
    return le<u32>(a, 0xc) == le<u32>(b, 0xc);
}

u32 hash_chave_16(const void* k) noexcept {
    return fnv1a_u32(le<u32>(k, 0xc)) ^ fnv1a_u32(le<u32>(k, 8)) ^ fnv1a_u32(le<u32>(k, 0));
}

u32 chave_alta(u64 k) noexcept { return static_cast<u32>(k >> 32); }
u64 chave_nao(u64 k) noexcept { return ~k; }
u32 chave_byte_topo(u64 k) noexcept { return static_cast<u32>(k >> 56); }
u64 chave_idade_us(u64 k) noexcept { return (0xffffffull - ((k >> 32) & 0xffffff)) * 1000000ull; }
u64 chave_monta(u32 prio, i32 tempo, u32 seq) noexcept {
    u64 t = static_cast<u64>(static_cast<i64>(tempo));
    if (t > 0xffffff) t = 0xffffff;
    const u64 p = prio > 0xff ? 0xff : prio;
    return (((p << 24) | (0xffffff - t)) << 32) | static_cast<u32>(~seq);
}

const u8* elemento_8(const u8* obj, i32 i) noexcept {
    return reinterpret_cast<const u8*>(le<u64>(obj, 0x20) +
                                       static_cast<u64>(static_cast<i64>(i)) * 8);
}
float elemento_8_float(const u8* obj, i32 i) noexcept { return le<float>(elemento_8(obj, i), 0); }

u64 ponteiro_por_tipo(const u8* obj, i32 t) noexcept {
    return le<u64>(obj, t == 1 ? 0x20 : t == 2 ? 0x28 : 0x18);
}

i64 distancia_64(const i64* a, const i64* b) noexcept {
    return static_cast<i64>(static_cast<u64>(*a) - static_cast<u64>(*b)) >> 6;
}
i64 distancia_64v(i64 a, i64 b) noexcept { return distancia_64(&b, &a); }  // trocados no thunk

u64* tabela_ponteiros(u64* out, i32 idx) noexcept {
    // Endereços (.rdata) das 4 entradas por idx, na ordem da tabela de salto.
    static const u32 t[7][4] = {
        {0x4b38, 0x4b50, 0x4b68, 0x4b80}, {0x4a38, 0x4a58, 0x4a78, 0x4a98},
        {0x4c98, 0x4cb8, 0x4cd8, 0x4cf8}, {0x4c20, 0x4c40, 0x4c58, 0x4c78},
        {0x4ba0, 0x4bc0, 0x4be0, 0x4c00}, {0x4ab8, 0x4ad8, 0x4af8, 0x4b18},
        {0x4d10, 0x4d30, 0x4d50, 0x4d70}};
    for (int i = 0; i < 4; i++)
        out[i] = static_cast<u32>(idx) > 6 ? 0 : 0x1410c0000ull + t[idx][i];
    return out;
}

}  // namespace d3priv
