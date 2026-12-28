// Phase 3 ANIM-3. See include/d3priv/anim_c.hpp. Comparisons written as in the
// original (NaN follows the same branch); do not reassociate the sums.

#include "d3priv/anim_c.hpp"

#include "d3priv/anim_a.hpp"  // round_f32_i32

#include <cmath>
#include <cstring>

namespace d3priv {
namespace {

constexpr float kPi = 3.1415927410125732f;      // 0x40490fdb
constexpr float kMeioPi = 1.5707963705062866f;  // 0x3fc90fdb
constexpr float kDoisPi = 6.2831854820251465f;  // 0x40c90fdb
constexpr float k16Pi = 50.26548385620117f;     // 0x42490fdb
constexpr float kEps = 9.999999974752427e-07f;  // 0x358637bd

inline float minss(float a, float b) noexcept { return a < b ? a : b; }
inline float maxss(float a, float b) noexcept { return a > b ? a : b; }

inline float absf(float x) noexcept {
    std::uint32_t u;
    std::memcpy(&u, &x, 4);
    u &= 0x7fffffffu;
    std::memcpy(&x, &u, 4);
    return x;
}

inline std::uint32_t bitsf(float x) noexcept {
    std::uint32_t u;
    std::memcpy(&u, &x, 4);
    return u;
}

// cvttss2si: NaN and out of range give INT32_MIN.
inline std::int32_t cvtt(float x) noexcept {
    if (x >= -2147483648.0f && x < 2147483648.0f) return static_cast<std::int32_t>(x);
    return INT32_MIN;
}

// Byte access: overlap between objects of different types is valid.
template <class T>
inline T le(const void* p, std::size_t off = 0) noexcept {
    T v;
    std::memcpy(&v, static_cast<const std::uint8_t*>(p) + off, sizeof v);
    return v;
}
template <class T>
inline void grava(void* p, std::size_t off, T v) noexcept {
    std::memcpy(static_cast<std::uint8_t*>(p) + off, &v, sizeof v);
}
inline float lf(const float* p, int i) noexcept { return le<float>(p + i); }

// Maps v (clamped to +-16pi; NaN = -16pi) to [0, 2pi].
inline float enrola(float v) noexcept {
    float x = -k16Pi;
    if (v >= -k16Pi) x = minss(v, k16Pi);
    while (!(x >= 0.0f)) x += kDoisPi;
    if (x > kDoisPi) {
        do x += -kDoisPi;
        while (x > kDoisPi);
    }
    return x;
}

inline std::int32_t para_i32_x1000(float v) noexcept {
    float x = v * 1000.0f;
    x = x >= -2147483648.0f ? minss(x, 2147483648.0f) : -2147483648.0f;
    return cvtt(x);
}

// Clamped to [0, max]; NaN becomes 0.
inline float prende(float x, float max) noexcept { return x >= 0.0f ? minss(x, max) : 0.0f; }

inline float* decod_uv(float* dst, const std::uint8_t* src, float kalto, float kbaixo,
                       float base) noexcept {
    const float alto = static_cast<float>(src[1]), baixo = static_cast<float>(src[0]);
    const std::uint8_t b3 = src[3];
    grava(dst, 0, (alto * kalto + baixo * kbaixo) - base);
    const float alto2 = static_cast<float>(b3), baixo2 = static_cast<float>(src[2]);
    grava(dst, 4, (alto2 * kalto + baixo2 * kbaixo) - base);
    return dst;
}

}  // namespace

float acos_aprox_0_1(float x) noexcept {
    const float c = x >= 0.0f ? minss(x, 1.0f) : 0.0f;
    const float raiz = std::sqrt(1.0f - c);
    float p = 0.07426100224256516f - c * 0.018729299306869507f;
    p = p * c - 0.2121143937110901f;
    p = p * c + 1.5707287788391113f;
    return raiz * p;
}

float acos_aprox(float x) noexcept {
    if (x >= 0.0f) return acos_aprox_0_1(x);
    return kPi - acos_aprox_0_1(-x);
}

float asin_aprox_0_2pi(float x) noexcept {
    if (x >= 0.0f) return kMeioPi - acos_aprox_0_1(x);
    return enrola(acos_aprox_0_1(-x) - kMeioPi);
}

float angulo_distancia(float a, float b) noexcept {
    float x = enrola(b - a);
    if (x > kPi) x -= kDoisPi;
    return absf(x);
}

std::int32_t lerp_i32(const std::int32_t* a, const std::int32_t* b, float t) noexcept {
    const std::uint32_t vb = le<std::uint32_t>(b), va = le<std::uint32_t>(a);
    const float f = static_cast<float>(static_cast<std::int32_t>(vb - va)) * t;
    return static_cast<std::int32_t>(va + static_cast<std::uint32_t>(round_f32_i32(f)));
}

float resolve_quadratica(float a, float b, float c, float d, float e) noexcept {
    const float q = b / a;
    if (!(e >= kEps)) return (q - c) / d;
    const float disc = d * d - (c - q) * (e * 4.0f);
    if (!(disc > 0.0f)) return 0.0f;
    const float s = std::sqrt(disc);
    const float inv = 0.5f / e;
    const float r1 = (-s - d) * inv;
    const float r2 = (s - d) * inv;
    return maxss(r1, r2);
}

void tempo_para_i32_x100(void* obj, float v) noexcept {
    float x = v * 100.0f;
    x = x >= -2147483648.0f ? minss(x, 2147483648.0f) : -2147483648.0f;
    grava(obj, 0x18, cvtt(x));
}

void vec4_para_i32_x1000(void* obj, const float* v4) noexcept {
    grava(obj, 0x1c, para_i32_x1000(lf(v4, 0)));
    grava(obj, 0x24, para_i32_x1000(lf(v4, 2)));
    grava(obj, 0x20, para_i32_x1000(lf(v4, 1)));
    grava(obj, 0x28, para_i32_x1000(lf(v4, 3)));
}

void vec2_para_i32_x1000(void* obj, const float* v2) noexcept {
    grava(obj, 0x08, static_cast<std::uint16_t>(le<std::uint16_t>(obj, 0x08) & 0xdfffu));
    grava(obj, 0x1c, para_i32_x1000(lf(v2, 0)));
    grava(obj, 0x24, para_i32_x1000(lf(v2, 0)));
    grava(obj, 0x20, para_i32_x1000(lf(v2, 1)));
    grava(obj, 0x28, para_i32_x1000(lf(v2, 1)));
}

void cor_f32_para_rgba8(std::uint8_t* out, const float* c4) noexcept {
    for (int i = 0; i < 4; i++)
        out[i] = static_cast<std::uint8_t>(round_f32_i32(prende(lf(c4, i), 1.0f) * 255.0f));
}

float* decod_normal_u8x3(float* dst, const std::uint8_t* src) noexcept {
    constexpr float k = 0.003921568859368563f;  // ~1/255
    const auto conv = [](std::uint8_t b) {
        const float f = static_cast<float>(b) * k;
        return (f + f) - 1.0f;
    };
    const std::uint8_t b0 = src[0], b1 = src[1];
    grava(dst, 0, conv(b0));
    const std::uint8_t b2 = src[2];
    grava(dst, 4, conv(b1));
    grava(dst, 8, conv(b2));
    return dst;
}

float* decod_uv_u16x2_64(float* dst, const std::uint8_t* src) noexcept {
    return decod_uv(dst, src, 0.5f, 0.001953125f, 64.0f);
}

float* decod_uv_u16x2_4(float* dst, const std::uint8_t* src) noexcept {
    return decod_uv(dst, src, 0.03125f, 0.0001220703125f, 4.0f);
}

std::uint32_t* codif_uv_u16x2(std::uint32_t* dst, const float* src) noexcept {
    constexpr float kMax = 127.98999786376953f;
    float x = prende(lf(src, 0) + 64.0f, kMax);
    float y = prende(lf(src, 1) + 64.0f, kMax);
    x = (x + x) + 32768.0f;
    y = (y + y) + 32768.0f;
    grava(dst, 0, (bitsf(y) << 16) + (bitsf(x) & 0xffffu));
    return dst;
}

std::uint32_t* codif_normal_u8x3(std::uint32_t* dst, const float* src) noexcept {
    const auto escala = [](float v) { return prende((v + 1.0f) * 127.99500274658203f, 255.0f); };
    const float x = escala(lf(src, 0)), y = escala(lf(src, 1)), z = escala(lf(src, 2));
    const std::uint32_t bz = bitsf(z + 8388608.0f), by = bitsf(y + 32768.0f),
                        bx = bitsf(x + 8388608.0f);
    grava(dst, 0, ((bz & 0xffu) << 16) | (by & 0xff00u) | (bx & 0xffu));
    return dst;
}

void catmull_rom_vec3(const float* p0, const float* p1, const float* p2, const float* p3,
                      float t, float* out) noexcept {
    const float t2 = t * t;
    const float dois_t2 = t2 + t2;
    const float t3 = t2 * t;
    const float w0 = ((dois_t2 - t3) - t) * 0.5f;
    const float w1 = (t3 * 3.0f - t2 * 5.0f) * 0.5f + 1.0f;
    const float w2 = (dois_t2 - (t3 * 3.0f) * 0.5f) + t * 0.5f;
    const float w3 = (t3 - t2) * 0.5f;
    float o[3];
    for (int i = 0; i < 3; i++)
        o[i] = (w3 * lf(p3, i) + w2 * lf(p2, i)) + (w1 * lf(p1, i) + w0 * lf(p0, i));
    // x adds in the other order: (w0p0 + w2p2) + (w1p1 + w3p3)
    o[0] = (w0 * lf(p0, 0) + w2 * lf(p2, 0)) + (w1 * lf(p1, 0) + w3 * lf(p3, 0));
    grava(out, 0, o[0]);
    grava(out, 8, o[2]);
    grava(out, 4, o[1]);
}

float ponto_mais_proximo_segmento(const float* seg, const float* p, float* out) noexcept {
    const float len = lf(seg, 6);
    const float dx = len * lf(seg, 3), dy = len * lf(seg, 4), dz = len * lf(seg, 5);
    float t = ((lf(p, 0) - lf(seg, 0)) * dx + (lf(p, 1) - lf(seg, 1)) * dy) +
              (lf(p, 2) - lf(seg, 2)) * dz;
    t /= (dy * dy + dx * dx) + dz * dz;
    const float u = t >= 0.0f ? minss(t, 1.0f) : 0.0f;
    const float cx = dx * u + lf(seg, 0);
    const float cy = dy * u + lf(seg, 1);
    const float cz = dz * u + lf(seg, 2);
    grava(out, 0, cx);
    grava(out, 4, cy);
    grava(out, 8, cz);
    // rereads p after writing out
    const float ez = lf(p, 2) - cz, ex = lf(p, 0) - cx, ey = lf(p, 1) - cy;
    return std::sqrt((ey * ey + ex * ex) + ez * ez);
}

float* raio_ponto(const float* raio, float* out) noexcept {
    float x = lf(raio, 3), y = lf(raio, 4), z = lf(raio, 5);
    const float n = std::sqrt((y * y + x * x) + z * z);
    if (n > kEps) {
        const float inv = 1.0f / n;
        x = inv * x;
        y = inv * y;
        z = inv * z;
    }
    const float d = lf(raio, 6);
    const float ox = x * d + lf(raio, 0);
    const float oy = y * d + lf(raio, 1);
    const float oz = z * d + lf(raio, 2);
    grava(out, 0, ox);
    grava(out, 4, oy);
    grava(out, 8, oz);
    return out;
}

std::int32_t uianim_curva_avalia_vec2(const UiCurva* c, float t, float* out) noexcept {
    if (c->n == 0) return 0;
    const UiNo* no = c->inicio;
    const UiChave* primeira = no->chave;
    // raw copy of a key (out may fall over it)
    const auto copia = [out](const UiChave* k) {
        grava(out, 0, le<std::uint32_t>(k, 8));
        grava(out, 4, le<std::uint32_t>(k, 12));
        return 1;
    };
    if (!(t >= le<float>(primeira))) return copia(primeira);
    const UiChave* ultima = c->fim->chave;
    if (t > le<float>(ultima)) return copia(ultima);

    while (no != nullptr) {
        const UiNo* atual = no;
        const UiChave* k1 = atual->chave;
        no = atual->prox;
        const float t1 = le<float>(k1);
        if (t >= t1) continue;

        const UiChave* k0 = atual->ant->chave;
        const float t0 = le<float>(k0);
        const float a0 = le<float>(k0, 8), a1 = le<float>(k0, 12);
        float x = le<float>(k1, 8), y = le<float>(k1, 12);
        const std::int32_t ease = le<std::int32_t>(k1, 4);
        const float u = (t - t0) / (t1 - t0);
        if (ease == 0 || ease == 1) {
            const float h = (3.0f - (u + u)) * (u * u);
            x = (x - a0) * h + a0;
            y = (y - a1) * h + a1;
        } else if (ease == 2) {
            x = (x - a0) * u + a0;
            y = (y - a1) * u + a1;
        } else {
            // step: u == 1, NaN or |1-u| < 1e-6 stay on the arrival key
            const bool chegada = u == 1.0f || std::isnan(u) || !(absf(1.0f - u) >= kEps);
            if (!chegada) {
                x = a0;
                y = a1;
            }
        }
        grava(out, 0, x);
        grava(out, 4, y);
        return 1;
    }
    return copia(ultima);
}

float* vec3_reflete_plano(const float* plano, float* out, const float* in) noexcept {
    // everything is read before the first write
    const float x = plano[0], y = plano[1], z = plano[2], d = plano[3];
    const float ix = in[0], iy = in[1], iz = in[2];
    const float yy = y * iy;
    const float xy = x * ix + yy;
    const float xy2 = xy + xy;
    const float zd = (z + z) * iz + (d + d);
    out[0] = ix - (zd + xy2) * x;
    out[1] = iy - (zd + xy2) * y;
    out[2] = iz - (zd + (((x + x) * ix + yy) + yy)) * z;
    return out;
}

}  // namespace d3priv
