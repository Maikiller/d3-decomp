// PURAS-CORE lote 1: ver include/d3priv/pano_a.hpp. Compilar com -ffp-contract=off.
// A ordem das operacoes em float e a ordem de leitura/escrita seguem o assembly.
#include "d3priv/pano_a.hpp"

#include "core_pool.hpp"
#include "d3priv/anim_b.hpp"  // transform_aplica_a (4a6e20), transform_interpola_sem_escala (eac920)
#include "d3priv/col_a.hpp"   // esfera_em_frustum (eae620), ponto_mais_proximo_capsula (eb4a90)
#include "d3priv/mov_a.hpp"   // quat_rotaciona_vec3 (18c7b0)
#include "d3priv/rnd_b.hpp"   // mat4_copia (18ca00)

#include <cmath>
#include <utility>

namespace d3priv {
using namespace core;
namespace {

using BlocosPano = pool::Blocos<0x168>;
using namespace pool;

float lerp_em(const void* a, const void* b, float t, i64 o) noexcept {
    return (F(b, o) - F(a, o)) * t + F(a, o);
}

}  // namespace

// ---- pool ----
void* pool_blocos_elemento(const void* p, u16 i) noexcept { return BlocosPano::em(p, i); }
void* pool_blocos_busca(const void* p, u32 id) noexcept { return busca<BlocosPano>(p, id); }
void pool_blocos_zera(void* p) noexcept { zera<BlocosPano>(p); }
void pool_blocos_libera(void* p, void* e) noexcept { libera<BlocosPano>(p, e); }
void pool_blocos_libera_id(void* p, u32 id) noexcept { libera_id<BlocosPano>(p, id); }
void* pool_blocos_proximo(const void* p, u16* it, void** cur) noexcept {
    return proximo_blocos<BlocosPano>(p, it, cur);
}
void pool_2b18_zera(void* p) noexcept { zera<Plano<0x2b18>>(p); }
void* pool_2b18_busca(const void* p, u32 id) noexcept { return busca<Plano<0x2b18>>(p, id); }
void* pool_2b18_proximo(const void* p, u16* it, void** cur) noexcept {
    return proximo<0x2b18>(p, it, cur);
}
void pool_94_zera(void* p) noexcept { zera<Plano<0x94>>(p); }
void pool_94_libera(void* p, void* e) noexcept { libera<Plano<0x94>>(p, e); }
void pool_94_libera_id(void* p, u32 id) noexcept { libera_id<Plano<0x94>>(p, id); }
void* pool_94_busca(const void* p, u32 id) noexcept { return busca<Plano<0x94>>(p, id); }
void* pool_94_proximo(const void* p, u16* it, void** cur) noexcept {
    return proximo<0x94>(p, it, cur);
}
void pool_27c_zera(void* p) noexcept { zera<Plano<0x27c>>(p); }
void pool_27c_libera(void* p, void* e) noexcept { libera<Plano<0x27c>>(p, e); }

// ---- ordenacao ----
void ordena_u64(u64* ini, u64* fim, i64 limite) noexcept {
    while (fim - ini > 32 && limite > 0) {
        u64* const ult = fim - 1;
        std::swap(*mediana9_u64(ini, fim), *ult);
        u64 *i = ini, *j = ult, *ig_e = ini, *ig_d = ult;  // iguais ao pivo vao para as pontas
        for (;;) {
            const u64 piv = *ult;
            while (*i < piv) i++;
            u64 v;
            do {
                v = *--j;
            } while (piv < v && j != ini);
            if (i >= j) break;
            std::swap(*i, *j);
            if (*i == *ult) std::swap(*ig_e++, *i);
            if (*j == *ult) std::swap(*--ig_d, *j);
            i++;
        }
        std::swap(*i, *ult);
        u64* e = i - 1;
        i++;
        for (u64* k = ini; k + 1 < ig_e; k++, e--) std::swap(*k, *e);
        for (u64* k = ult - 1; k > ig_d; k--, i++) std::swap(*i, *k);
        limite >>= 1;
        ordena_u64(ini, e + 1, limite);
        ini = i;
    }
    if (fim - ini > 32) ordena_u64_heap(ini, fim);
    else if (fim > ini) ordena_u64_insercao(ini, fim);
}
void ordena_u64_insercao(u64* ini, u64* fim) noexcept {
    for (u64* i = ini + 1; i != fim; i++) {
        const u64 v = *i;
        u64* b = i;
        while (b != ini && v < b[-1]) {
            *b = b[-1];
            b--;
        }
        *b = v;
    }
}
u64* mediana3_u64(u64* a, u64* b, u64* c) noexcept {
    if (*a < *b) return *b < *c ? b : *a < *c ? c : a;
    return *a < *c ? a : *b < *c ? c : b;
}
u64* mediana9_u64(u64* ini, u64* fim) noexcept {
    u64* const ult = fim - 1;
    u64* const meio = ini + (fim - ini) / 2;
    const i64 p = (ult - ini + 1) / 8;
    u64* a = mediana3_u64(ini, ini + p, ini + 2 * p);
    u64* b = mediana3_u64(meio - p, meio, meio + p);
    u64* c = mediana3_u64(ult - 2 * p, ult - p, ult);
    return mediana3_u64(a, b, c);
}
void heap_sobe_u64(u64* h, i64 topo, i64 buraco, const u64* v) noexcept {
    while (buraco > topo) {
        const i64 pai = (buraco - 1) >> 1;
        if (!(h[pai] < *v)) break;
        h[buraco] = h[pai];
        buraco = pai;
    }
    h[buraco] = *v;
}
void heap_ajusta_u64(u64* h, i64 buraco, i64 n, const u64* v) noexcept {
    const i64 topo = buraco;
    i64 f = 2 * buraco + 2;
    while (f < n) {
        const i64 m = h[f] >= h[f - 1] ? f : f - 1;
        h[buraco] = h[m];
        buraco = m;
        f = 2 * m + 2;
    }
    if (f == n) {
        h[buraco] = h[f - 1];
        buraco = f - 1;
    }
    heap_sobe_u64(h, topo, buraco, v);
}
void ordena_u64_heap(u64* ini, u64* fim) noexcept {
    heap_cria_u64(ini, fim);
    heap_ordena_u64(ini, fim);
}
void heap_cria_u64(u64* ini, u64* fim) noexcept {
    const i64 n = fim - ini;
    if (n < 2) return;
    for (i64 k = n / 2 - 1; k >= 0; k--) {
        const u64 v = ini[k];
        heap_ajusta_u64(ini, k, n, &v);
    }
}
void heap_ordena_u64(u64* ini, u64* fim) noexcept {
    while (fim - ini > 1) {
        const u64 v = *--fim;
        *fim = *ini;
        heap_ajusta_u64(ini, 0, fim - ini, &v);
    }
}

// ---- animacao / particula ----
void anim_mistura_inicia(void* q) noexcept {
    W(q, 0, 1.0f);
    gr<u32>(q, 4, 0);
    gr<u32>(q, 8, 0);
    gr<u64>(q, 0xc, ~0ull);
    gr<u32>(q, 0x14, ~0u);
}
void anim_quadro_inicia(void* q) noexcept {
    gr<u64>(q, 0, 0);
    W(q, 8, 1.0f);
    gr<u32>(q, 0xc, 0);
    gr<u32>(q, 0x10, 0);
    anim_mistura_inicia(desl(q, 0x14));
}
i32 anim_controle_avanca(void* c, void* quadro, float dt) noexcept {
    anim_quadro_inicia(quadro);
    const float t = mins(dt + F(c, 0), F(c, 4));
    W(c, 0, t);
    W(quadro, 4, t);
    gr<u32>(quadro, 8, D(c, 4));
    const u32 saida = D(c, 8);
    float peso = 0.0f;
    if (saida != 0) {
        const float s = mins(dt + F(c, 0x10), F(c, 0x18));
        W(c, 0x10, s);
        const float r = s / F(c, 0x18);
        if (r >= 0.0f) peso = mins(r, 1.0f);
    }
    W(c, 0x14, peso);
    u32 estado = 0;
    if (D(c, 0xc) != 0) {
        if (saida == 0) {
            estado = 1;
        } else {
            if (!(F(c, 0x18) > F(c, 0x10))) return 0;
            W(quadro, 0xc, peso);
            gr<u32>(quadro, 0x10, D(c, 0x14));
            estado = 2;
        }
    } else if (!(F(c, 4) > F(c, 0))) {
        return 0;
    }
    gr<u32>(quadro, 0, estado);
    return 1;
}
void curva_min_max(const void* c, float* mn, float* mx) noexcept {
    gr<u32>(mn, 0, D(le<const u8*>(c, 0x20), 0));
    gr<u32>(mx, 0, D(le<const u8*>(c, 0x20), 4));
    for (i32 i = 1; i < le<i32>(c); i++) {
        *mn = mins(F(le<const u8*>(c, 0x20), 12 * static_cast<i64>(i)), *mn);
        *mx = maxs(F(le<const u8*>(c, 0x20), 12 * static_cast<i64>(i) + 4), *mx);
    }
}
i32 emissor_tem_segunda_curva(const void* p) noexcept {
    return (le<u8>(p, 0xc) & 4) != 0 && D(p, 0x14) != 0;
}
float emissor_vida_maxima(const void* p) noexcept {
    float mn, mx, mx2;
    curva_min_max(desl(p, 0xf0), &mn, &mx);
    if (!emissor_tem_segunda_curva(p)) return mx;
    curva_min_max(desl(p, 0x360), &mn, &mx2);
    return maxs(mx2, mx);
}
u64 fila_retira_melhor(i32* n, void* itens, u32* resto) noexcept {
    i64 m = 0;
    const i32 qtd = *n;
    for (i32 i = 1; i < qtd; i++) {
        const u8 *a = desl(itens, 0x18 * m), *b = desl(itens, 0x18 * static_cast<i64>(i));
        const i32 ka = le<i32>(a, 0xc), kb = le<i32>(b, 0xc);
        if (kb > ka || (kb == ka && !(F(a, 0x10) >= F(b, 0x10)))) m = i;
    }
    u8* e = desl(itens, 0x18 * m);
    const u64 r = le<u64>(e);
    *resto = D(e, 8);
    const u8* u = desl(itens, 0x18 * (static_cast<i64>(*n) - 1));
    std::memmove(e, u, 0x18);
    --*n;
    return r;
}
float pano_resolve_capsulas(void* p, const void* c) noexcept {
    float soma = 0.0f;
    float* v = reinterpret_cast<float*>(desl(p, 4));
    const i32 n = le<i32>(c, 0x390);
    for (i32 i = 0; i < n; i++) {
        const float x = v[0], y = v[1], z = v[2];
        float r[3];
        ponto_mais_proximo_capsula(reinterpret_cast<const float*>(desl(c, 0x10 + 0x1c * static_cast<i64>(i))), r, v);
        v[0] = r[0];
        v[1] = r[1];
        v[2] = r[2];
        const float dx = x - r[0], dy = y - r[1], dz = z - r[2];
        soma = soma + ((dy * dy + dx * dx) + dz * dz);
    }
    return soma;
}
bool tipo_0_ou_5(i32 t) noexcept { return t == 0 || t == 5; }
i32 ator_valor_se_tipo_0_ou_5(const void* p) noexcept {
    return tipo_0_ou_5(le<i32>(p, 0x2a30)) ? le<i32>(p, 0x2a34) : -1;
}

// ---- memoria / geometria de tela ----
void* copia_faixa_128(const void* ini, const void* fim, void* dst) noexcept {
    const i64 bytes = static_cast<const u8*>(fim) - static_cast<const u8*>(ini);
    const i64 n = bytes / 0x128;
    if (n == 0) return dst;
    std::memmove(dst, ini, static_cast<std::size_t>(n * 0x128));
    return desl(dst, n * 0x128);
}
void* copia_faixa_1c(const void* ini, const void* fim, void* dst) noexcept {
    const u8* s = static_cast<const u8*>(ini);
    u8* o = static_cast<u8*>(dst);
    for (; s != fim; s += 0x1c, o += 0x1c)
        for (int k = 0; k < 0x1c; k += 4) gr<u32>(o, k, D(s, k));
    return o;
}
void* copia_9c(void* dst, const void* src) noexcept {
    std::memmove(dst, src, 0x9c);
    return dst;
}
i32 tri_buffer_adiciona(void* b, const float* xy, float z, const u8* cor) noexcept {
    const i32 n = le<i32>(b);
    if (n >= 0x100) return 0;
    const u32 c = static_cast<u32>(cor[3]) << 24 | static_cast<u32>(cor[0]) << 16 |
                  static_cast<u32>(cor[1]) << 8 | cor[2];
    u8* v = le<u8*>(b, 8) + static_cast<i64>(n) * 0x30;
    for (int k = 0; k < 3; k++, v += 0x10) {
        gr<u32>(v, 0, D(xy, 8 * k));
        gr<u32>(v, 4, D(xy, 8 * k + 4));
        W(v, 8, z);
        gr<u32>(v, 0xc, c);
    }
    gr<i32>(b, 0, le<i32>(b) + 1);
    return 1;
}
i32 tri_buffer_le(const void* b, i32 i, float* xy) noexcept {
    // o limite e em vertices, mas o indice e em triangulos: erro da original, mantido
    if (i < 0 || i >= static_cast<i32>(D(b) * 3u)) return 0;
    const u8* v = le<const u8*>(b, 8) + static_cast<i64>(static_cast<i32>(static_cast<u32>(i) * 3u)) * 0x10;
    for (int k = 0; k < 3; k++) {
        gr<u32>(xy, 8 * k, D(v, 0x10 * k));
        gr<u32>(xy, 8 * k + 4, D(v, 0x10 * k + 4));
    }
    return 1;
}

// ---- instancia de modelo ----
void instancia_testa_frustum(void* o, const void* vis, const float* fr) noexcept {
    if (!(le<u8>(o, 0x250) & 1)) return;
    float x, y, z, r;
    if (const void* b = le<const void*>(o, 0x1c8)) {
        const float mx = F(b, 0x104), my = F(b, 0x108), mz = F(b, 0x10c);
        x = (mx + F(b, 0xf8)) * 0.5f;
        y = (my + F(b, 0xfc)) * 0.5f;
        z = (mz + F(b, 0x100)) * 0.5f;
        const float dx = mx - x, dy = my - y, dz = mz - z;
        r = std::sqrt((std::fabs(dy * dy) + std::fabs(dx * dx)) + std::fabs(dz * dz));
    } else {
        x = F(vis, 0xc8);
        y = F(vis, 0xcc);
        z = F(vis, 0xd0);
        r = F(vis, 0xd4);
    }
    float e[4];
    e[3] = r * F(o, 0xbc);
    for (int k = 0; k < 3; k++)
        e[k] = (y * F(o, 0x138 + 4 * k) + x * F(o, 0x128 + 4 * k)) +
               (z * F(o, 0x148 + 4 * k) + F(o, 0x158 + 4 * k));
    const u32 f = esfera_em_frustum(fr, e) ? D(o, 0x250) | 1u : D(o, 0x250) & ~1u;
    gr<u32>(o, 0x250, f);
}
void instancia_prepara_desenho(void* out, const void* a, const void* mat, const void* s,
                               const void* geo, const float* mundo, i32 nossos,
                               const void* ossos, u32 flags, u64 extra) noexcept {
    if (D(s, 0x38) == ~0u) mat4_copia(reinterpret_cast<float*>(desl(out, 0x54)), mundo);
    gr<u32>(out, 0x150, flags);
    gr<u32>(out, 0x168, D(s, 0xc));
    gr<u32>(out, 0x178, D(s, 0x38));
    gr<u32>(out, 0x17c, D(s, 0x3c));
    gr<u32>(out, 0x180, D(s, 0x28));
    gr<u64>(out, 0x170, le<u64>(s, 0x30));
    gr<u64>(out, 0x158, extra);
    gr<const void*>(out, 0x160, geo);
    gr<u32>(out, 0x1a8, D(mat, 0x168));
    gr<u32>(out, 0x11c, D(mat, 0x2e4) != ~0u ? D(mat, 0x2e4) : D(mat, 0x2e0));
    gr<u32>(out, 0x120, D(mat, 0x2e8));
    gr<u32>(out, 0x118, D(mat, 0x2ec));
    gr<i32>(out, 0x94, nossos);
    if (nossos != 0) std::memcpy(desl(out, 0x98), ossos, static_cast<std::size_t>(nossos) * 8);
    if (!(D(geo) & 0xa000)) {
        gr<u64>(out, 0x188, le<u64>(geo, 0x188) + 0xa8);
        gr<u64>(out, 0x190, le<u64>(geo, 0x188) + 0xb8);
        gr<u64>(out, 0x198, le<u64>(geo, 0x188) + 0x98);
    }
    gr<u32>(out, 0x124, D(mat, 0x1f8) != 0 ? D(mat, 0x1f4) : 0);
    gr<u32>(out, 0x128, D(a, 0x1e0));
    gr<u32>(out, 0x12c, D(mat, 0x1f8));
    gr<u32>(out, 0x130, D(mat, 0x1fc));
    const float f = F(mat, 0x214);
    if (f > 0.0f) {
        const float t = f / F(mat, 0x218);
        const float k = (3.0f - (t + t)) * (t * t);  // smoothstep
        W(out, 0x134, k * F(mat, 0x21c));
        W(out, 0x138, k * F(mat, 0x220));
        W(out, 0x13c, k * F(mat, 0x224));
    }
    const float g = F(mat, 0x22c);
    if (difere(g, 0.0f)) {
        const float t = g / F(mat, 0x230);
        const float k = (3.0f - (t + t)) * (t * t);
        const float resto = 1.0f - k;
        W(out, 0x140, k * F(mat, 0x234) + resto);
        W(out, 0x144, k * F(mat, 0x238) + resto);
        W(out, 0x148, k * F(mat, 0x23c) + resto);
    }
    gr<const void*>(out, 0x1b0, a);
}
void instancia_transform_anexo(const void* o, const void* anexo, float* out) noexcept {
    float t[8];
    transform_aplica_a(reinterpret_cast<const float*>(desl(o, 0xf0)), t,
                       reinterpret_cast<const float*>(desl(anexo, 0x44)));
    std::memcpy(out, t, 28);
}
u32 tabela_valor(const void* o, i32 i) noexcept {
    const void* t = le<const void*>(o, 0x18);
    if (t == nullptr || i >= le<i32>(t, 0x50)) return 0;
    return D(le<const void*>(t, 0x48), 4 * static_cast<i64>(i));
}
i32 conjunto_u64_contem(const void* o, u64 chave) noexcept {
    const void* const* baldes = le<const void* const*>(o, 0x60);
    if (baldes == nullptr) return 0;
    for (const void* n = baldes[fmix64(chave) & (le<u64>(o, 0x58) - 1)]; n != nullptr; n = le<const void*>(n))
        if (le<u64>(n, 8) == chave) return 1;
    return 0;
}
void instancia_atualiza_esfera(void* o) noexcept {
    const void* b = le<const void*>(o, 0x1c8);
    const float esc = F(o, 0xbc);
    float q[4], c[3], d[3], r[3];
    std::memcpy(q, desl(o, 0xa0), 16);
    for (int k = 0; k < 3; k++) {
        const float mn = F(b, 0xf8 + 4 * k), mx = F(b, 0x104 + 4 * k);
        d[k] = mx - mn;
        c[k] = ((mn + mx) * 0.5f) * esc;
    }
    quat_rotaciona_vec3(q, r, c);
    for (int k = 0; k < 3; k++) W(o, 0xc0 + 4 * k, F(o, 0xb0 + 4 * k) + r[k]);
    W(o, 0xcc, (std::sqrt((d[1] * d[1] + d[0] * d[0]) + d[2] * d[2]) * esc) * 0.5f);
}
float* transform_inverso_de(float* out, const void* o) noexcept {
    const float s = 1.0f / F(o, 0x124);
    out[7] = s;
    out[0] = -F(o, 0x108);
    out[1] = -F(o, 0x10c);
    out[2] = -F(o, 0x110);
    out[3] = F(o, 0x114);
    const float v[3] = {-F(o, 0x118), -F(o, 0x11c), -F(o, 0x120)};
    float r[3];
    quat_rotaciona_vec3(out, r, v);
    out[6] = s * r[2];
    out[4] = s * r[0];
    out[5] = s * r[1];
    return out;
}
i32 instancia_tem_material(const void* o) noexcept { return D(o, 0x178) != ~0u; }
i32 instancia_oculta(const void* o, u32 filtro) noexcept {
    const u32 f = D(o, 0x250);
    if (!(f & 1) || (f & 2)) return 1;
    if ((filtro & 1) && instancia_tem_material(o)) return 1;
    if ((filtro & 2) && !(le<u8>(o, 0x244) & 0x20)) return 1;
    return 0;
}
i32 camera_estado_igual(const void* a, const void* b) noexcept {
    for (i64 o : {0x10, 0x14, 0x18, 0xc, 0, 4, 8, 0x44, 0x4c, 0x50})
        if (difere(F(b, o), F(a, o))) return 0;
    const u32 d = D(a, 0x40) - D(b, 0x40);
    if (d == 0x80000000u || (d & 0x7fffffffu) >= 2) return 0;
    if (D(a, 0x3c) != D(b, 0x3c)) return 0;
    for (i64 o : {0x48, 0x1c, 0x20, 0x24, 0x28, 0x2c, 0x30})
        if (difere(F(b, o), F(a, o))) return 0;
    return 1;
}
void camera_estado_interpola(void* out, const void* a, const void* b, float t) noexcept {
    for (int k = 0; k < 0x78; k += 4) gr<u32>(out, k, D(a, k));
    transform_interpola_sem_escala(static_cast<const float*>(a), static_cast<const float*>(b), t,
                                   static_cast<float*>(out));
    for (i64 o : {0x44, 0x4c, 0x50}) W(out, o, lerp_em(a, b, t, o));
    for (i64 o : {0x54, 0x60}) {  // cada terno e lido inteiro antes de ser escrito
        const float x = lerp_em(a, b, t, o), y = lerp_em(a, b, t, o + 4), z = lerp_em(a, b, t, o + 8);
        W(out, o, x);
        W(out, o + 4, y);
        W(out, o + 8, z);
    }
}
void* arvore_inicia(void* p) noexcept {
    gr<u32>(p, 0, 0);
    gr<u64>(p, 8, 0);
    gr<u64>(p, 0x10, 0);
    gr<u32>(p, 0x18, 0);
    gr<u32>(p, 0x28, 0x18);
    gr<u32>(p, 0x2c, 0xa);
    gr<u32>(p, 0x30, 0);
    gr<u64>(p, 0x38, 0);
    gr<u32>(p, 0x40, 0x20200);
    gr<u64>(p, 0x48, 0);
    gr<u32>(p, 0x50, 0x600df00d);
    gr<void*>(p, 0x20, desl(p, 0x28));
    gr<u32>(p, 0x58, 1);
    return p;
}
i32 evento_ui_aceito(i32 ev) noexcept { return ev == 0x13 || ev == 2 || ev == 0x25 || ev == 1; }

}  // namespace d3priv
