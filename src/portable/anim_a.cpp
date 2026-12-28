// Contrato e proveniência: d3priv/anim_a.hpp. Comparações reproduzem COMISS:
//   jae = (a >= b); jb = !(a >= b); jbe = !(a > b). A ordem dos operandos e das
// leituras/escritas segue o assembly (importa para NaN e sobreposição).

#include "d3priv/anim_a.hpp"

#include <cstring>

#ifdef __clang__
#  pragma STDC FP_CONTRACT OFF
#elif defined(__GNUC__)
#  pragma GCC optimize("fp-contract=off")
#endif

namespace d3priv {
namespace {

using std::int32_t;
using std::uint32_t;
using std::uint8_t;

constexpr float kEps = 9.999999974752427e-07f;  // 0x140fcd918 (0x358637bd)
constexpr float kQuaseUm = 0x1.ffffdep-1f;       // 0x141048f08 (0x3f7fffef)
constexpr float kQuadro = 0x1.111112p-6f;       // 0x140fe5bfc (1/60, 0x3c888889)

// CVTTSS2SI de 32 bits: fora da faixa ou NaN vira INT_MIN.
inline int32_t trunca(float x) noexcept {
    if (x >= -2147483648.0f && x < 2147483648.0f) return static_cast<int32_t>(x);
    return INT32_MIN;
}

// aritmética inteira com estouro em complemento de 2, como ADD/SUB/IMUL
inline int32_t soma(int32_t a, int32_t b) noexcept {
    return static_cast<int32_t>(static_cast<uint32_t>(a) + static_cast<uint32_t>(b));
}
inline int32_t sub(int32_t a, int32_t b) noexcept {
    return static_cast<int32_t>(static_cast<uint32_t>(a) - static_cast<uint32_t>(b));
}

template <class T>
inline T le(const void* p) noexcept {
    T v;
    std::memcpy(&v, p, sizeof v);
    return v;
}

inline const uint8_t* chave(const Curva* c, int32_t i, int stride) noexcept {
    return static_cast<const uint8_t*>(c->chaves) + static_cast<std::ptrdiff_t>(i) * stride;
}
inline float f(const uint8_t* k, int off) noexcept { return le<float>(k + off); }
inline int32_t d(const uint8_t* k, int off) noexcept { return le<int32_t>(k + off); }
inline void copia(void* dst, const void* src) noexcept {
    const uint32_t u = le<uint32_t>(src);
    std::memcpy(dst, &u, 4);
}

// busca linear: a partir de i, devolve o índice anterior à 1ª chave com !(t >= tempo)
template <int Stride>
inline int32_t busca(const uint8_t* chaves, int32_t n, int32_t i, float t) noexcept {
    for (; i < n; i++)
        if (!(t >= f(chaves + static_cast<std::ptrdiff_t>(i) * Stride, Stride - 4))) return i - 1;
    return sub(n, 1);
}

template <int Stride>
inline int32_t acha(const Curva* c, float t) noexcept {
    const int32_t n = c->n;
    if (n <= 0) return sub(n, 1);
    return busca<Stride>(static_cast<const uint8_t*>(c->chaves), n, 0, t);
}

// (t - t_i) / (t_{i+1} - t_i), com o tempo no fim da chave
inline float peso(const uint8_t* k, int stride, float t) noexcept {
    const float num = t - f(k, stride - 4);
    const float den = f(k, 2 * stride - 4) - f(k, stride - 4);
    return num / den;
}

// a + ((b - a) * p >> 8), truncado em 8 bits
inline uint8_t mistura_u8(uint8_t a, uint8_t b, int32_t p) noexcept {
    const int32_t prod = static_cast<int32_t>(static_cast<uint32_t>(int32_t{b} - int32_t{a}) *
                                              static_cast<uint32_t>(p));
    return static_cast<uint8_t>(a + static_cast<uint32_t>(prod >> 8));
}

inline void avalia_f32(const Curva* c, int32_t i, float t, float* out) noexcept {
    const uint8_t* k = chave(c, i, 8);
    const float v = f(k, 0);
    if (i == sub(c->n, 1)) {
        copia(out, k);
        return;
    }
    float u = peso(k, 8, t);
    u *= f(k, 8) - v;
    u += v;
    *out = u;
}

inline void avalia_cor(const Curva* c, int32_t i, float t, uint8_t* out) noexcept {
    const uint8_t* k = chave(c, i, 8);
    if (i == sub(c->n, 1)) {
        copia(out, k);
        return;
    }
    uint8_t a[4], b[4];
    std::memcpy(a, k, 4);
    std::memcpy(b, k + 8, 4);
    const int32_t p = trunca(peso(k, 8, t) * 256.0f);
    for (int j = 0; j < 4; j++) out[j] = mistura_u8(a[j], b[j], p);
}

}  // namespace

int32_t round_f32_i32(float x) noexcept {
    uint32_t u = le<uint32_t>(&x) & 0x7fffffffu;
    const float ax = le<float>(&u);
    if (ax > 8388607.0f) {
        if (x >= 0.0f) return trunca(x + 0.5f);
        return trunca(x - 0.5f);
    }
    // |x| pequeno (ou NaN): o arredondamento sai da mantissa após somar 2^23
    if (x > 0.0f) {
        const float y = x + 8388608.0f;
        return static_cast<int32_t>(le<uint32_t>(&y) & 0x7fffffu);
    }
    if (x >= 0.0f) return 0;
    const float y = x + -8388608.0f;
    return -static_cast<int32_t>(le<uint32_t>(&y) & 0x7fffffu);
}

void i32_escala(float k, int32_t* v) noexcept {
    *v = round_f32_i32(static_cast<float>(*v) * k);
}

void cor_escala(float k, uint8_t* rgba) noexcept {
    for (int j = 0; j < 4; j++)
        rgba[j] = static_cast<uint8_t>(round_f32_i32(static_cast<float>(rgba[j]) * k));
}

int32_t curva_acha_chave_12(const Curva* c, float t) noexcept { return acha<12>(c, t); }
int32_t curva_acha_chave_28(const Curva* c, float t) noexcept { return acha<28>(c, t); }
int32_t curva_acha_chave_8(const Curva* c, float t) noexcept { return acha<8>(c, t); }

int32_t curva_acha_chave_8_cache(const Curva* c, float t, const CacheCurva* h) noexcept {
    if (!(t >= h->t)) return acha<8>(c, t);
    const int32_t n = c->n;
    const int32_t i = soma(h->idx, 1);
    if (i >= n) return sub(n, 1);
    return busca<8>(static_cast<const uint8_t*>(c->chaves), n, i, t);
}

void curva_avalia_par(const Curva* c, float t, float* o1, float* o2) noexcept {
    const int32_t i = acha<12>(c, t);
    const uint8_t* k = chave(c, i, 12);
    if (i == sub(c->n, 1)) {
        copia(o1, k);
        copia(o2, k + 4);
        return;
    }
    const float u = peso(k, 12, t);
    float a = f(k, 12) - f(k, 0);
    a *= u;
    a += f(k, 0);
    *o1 = a;
    float b = f(k, 16) - f(k, 4);
    b *= u;
    b += f(k, 4);
    *o2 = b;
}

void curva_avalia_faixa_i32(const Curva* c, float frac, float t, int32_t* out) noexcept {
    const int32_t i = acha<12>(c, t);
    const uint8_t* k = chave(c, i, 12);
    const int32_t min0 = d(k, 0);
    const float x0 = static_cast<float>(sub(d(k, 4), min0)) * frac;
    if (i == sub(c->n, 1)) {
        *out = soma(round_f32_i32(x0), min0);
        return;
    }
    const int32_t v0 = soma(round_f32_i32(x0), min0);
    const float x1 = static_cast<float>(sub(d(k, 16), d(k, 12))) * frac;
    int32_t v1 = round_f32_i32(x1);
    float u = peso(k, 12, t);
    v1 = sub(soma(v1, d(k, 12)), v0);
    u *= static_cast<float>(v1);
    *out = soma(round_f32_i32(u), v0);
}

void curva_avalia_faixa_f32(const Curva* c, float frac, float t, float* out) noexcept {
    const int32_t i = acha<12>(c, t);
    const uint8_t* k = chave(c, i, 12);
    float v0 = f(k, 0);
    float r0 = f(k, 4) - v0;
    r0 *= frac;
    v0 += r0;
    if (i == sub(c->n, 1)) {
        *out = v0;
        return;
    }
    float u = peso(k, 12, t);
    float v1 = f(k, 16) - f(k, 12);
    v1 *= frac;
    v1 += f(k, 12);
    v1 -= v0;
    u *= v1;
    u += v0;
    *out = u;
}

void curva_avalia_faixa_cor(const Curva* c, float frac, float t, uint8_t* rgba) noexcept {
    const int32_t i = acha<12>(c, t);
    const uint8_t* k = chave(c, i, 12);
    const int32_t p = trunca(frac * 256.0f);
    if (i == sub(c->n, 1)) {
        for (int j = 0; j < 4; j++) rgba[j] = mistura_u8(k[j], k[4 + j], p);
        return;
    }
    uint8_t v0[4], v1[4];
    for (int j = 0; j < 4; j++) {
        v0[j] = mistura_u8(k[j], k[4 + j], p);
        v1[j] = mistura_u8(k[12 + j], k[16 + j], p);
    }
    const int32_t q = trunca(peso(k, 12, t) * 256.0f);
    for (int j = 0; j < 4; j++) rgba[j] = mistura_u8(v0[j], v1[j], q);
}

void curva_avalia_f32(const Curva* c, float t, float* out) noexcept {
    avalia_f32(c, acha<8>(c, t), t, out);
}

void curva_avalia_f32_cache(const Curva* c, float t, float* out, CacheCurva* h) noexcept {
    const int32_t i = curva_acha_chave_8_cache(c, t, h);
    h->idx = i;
    copia(&h->t, &t);
    avalia_f32(c, i, t, out);
}

void curva_avalia_cor(const Curva* c, float t, uint8_t* rgba) noexcept {
    avalia_cor(c, acha<8>(c, t), t, rgba);
}

void curva_avalia_cor_cache(const Curva* c, float t, uint8_t* rgba, CacheCurva* h) noexcept {
    const int32_t i = curva_acha_chave_8_cache(c, t, h);
    h->idx = i;
    copia(&h->t, &t);
    avalia_cor(c, i, t, rgba);
}

void vec3_lerp_por_eixo(const float* a, const float* b, const float* t3, float* out) noexcept {
    for (int j = 0; j < 3; j++) {
        float x = b[j] - a[j];
        x *= t3[j];
        x += a[j];
        out[j] = x;
    }
}

void curva_avalia_faixa_vec3(const Curva* c, const float* frac3, float t, float* out) noexcept {
    const int32_t i = acha<28>(c, t);
    const uint8_t* k = chave(c, i, 28);
    const float* k0 = reinterpret_cast<const float*>(k);
    if (i == sub(c->n, 1)) {
        vec3_lerp_por_eixo(k0, k0 + 3, frac3, out);
        return;
    }
    float a[3], b[3];
    vec3_lerp_por_eixo(k0, k0 + 3, frac3, a);
    vec3_lerp_por_eixo(k0 + 7, k0 + 10, frac3, b);
    const float u = peso(k, 28, t);
    float r[3];
    for (int j = 0; j < 3; j++) {
        float x = b[j] - a[j];
        x *= u;
        x += a[j];
        r[j] = x;
    }
    std::memcpy(out, r, sizeof r);
}

void curva_vec3_limites(const Curva* c, float* min3, float* max3) noexcept {
    const uint8_t* k = chave(c, 0, 28);
    for (int j = 0; j < 3; j++) copia(min3 + j, k + 4 * j);
    for (int j = 0; j < 3; j++) copia(max3 + j, k + 12 + 4 * j);
    for (int32_t i = 1; i < c->n; i++) {
        for (int j = 0; j < 3; j++) {
            // MINSS/MAXSS: empate ou NaN ficam com o valor acumulado
            const float lo = f(chave(c, i, 28), 4 * j);
            const float m = lo < min3[j] ? lo : min3[j];
            copia(min3 + j, &m);
            const float hi = f(chave(c, i, 28), 12 + 4 * j);
            const float n = hi > max3[j] ? hi : max3[j];
            copia(max3 + j, &n);
        }
    }
}

float curva_tempo_ciclo(const Curva* c, const TempoCurva* tp) noexcept {
    const int32_t periodo = tp->periodo;
    if (periodo == 0) return 0.0f;
    if (tp->modo == 0) return static_cast<float>(tp->t) / static_cast<float>(periodo);
    const float ini = c->inicio_laco;
    if (!(ini >= kEps) && !(kQuaseUm >= c->fim_laco)) {
        const float x = static_cast<float>(tp->t) / static_cast<float>(periodo);
        return x - static_cast<float>(trunca(x));
    }
    int32_t t = tp->t;
    const float p = static_cast<float>(periodo);
    const int32_t fim = trunca(p * c->fim_laco);
    if (t > fim) {
        const int32_t comeco = trunca(p * ini);
        const int32_t tam = sub(fim, comeco);
        if (tam == 0) return static_cast<float>(comeco) / p;
        t = soma(sub(t, comeco) % tam, comeco);
    }
    return static_cast<float>(t) / p;
}

float curva_fase_mistura(const Curva* c, const TempoCurva* tp) noexcept {
    float x = 1.0f - c->fim_laco;
    x *= tp->fase;
    x += c->fim_laco;
    return x;
}

float curva_tempo_ciclo_suave(const Curva* c, const TempoCurvaF* tp) noexcept {
    const float p = tp->periodo;
    // UCOMISS + JE: igual ou não ordenado
    if (p != p || p == 0.0f || p == kQuadro) return 0.0f;
    if (tp->modo == 0) return tp->t / p;
    float ini = c->inicio_laco;
    if (!(ini >= kEps) && !(kQuaseUm >= c->fim_laco)) {
        const float x = tp->t / p;
        return x - static_cast<float>(trunca(x));
    }
    float t = tp->t;
    float tam = p * c->fim_laco;
    if (t > tam) {
        ini *= p;
        tam -= ini;
        if (tam != tam || tam == 0.0f) return ini / p;
        t -= ini;
        const float voltas = static_cast<float>(trunca(t / tam));
        t -= voltas * tam;
        t = t > 0.0f ? t : 0.0f;  // MAXSS t, 0
        t += ini;
    }
    return t / p;
}

int32_t envelope_fase(const uint32_t* marcos, uint32_t t, float* out) noexcept {
    const uint32_t a = marcos[0];
    if (t < a) {
        *out = static_cast<float>(t) / static_cast<float>(a);
        return 0;
    }
    const uint32_t b = marcos[1];
    if (t < b) {
        *out = 1.0f;
        return 1;
    }
    const uint32_t fim = marcos[2];
    if (t < fim) {
        *out = static_cast<float>(fim - t) / static_cast<float>(fim - b);
        return 2;
    }
    *out = 0.0f;
    return 3;
}

}  // namespace d3priv
