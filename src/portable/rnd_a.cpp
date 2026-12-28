// Fase 3 RND-1: ver include/d3priv/rnd_a.hpp. Compilar sem contração em FMA.
// Os `!(a >= b)` reproduzem o sentido de comiss + salto (NaN incluído).

#include "d3priv/rnd_a.hpp"

#include <cmath>
#include <cstring>

#include "d3priv/anim_a.hpp"  // round_f32_i32
#include "d3priv/mov_a.hpp"   // quat_rotaciona_vec3

namespace d3priv {
namespace {

constexpr float kEps = 9.999999974752427e-07f;  // 0x358637bd

// maxss/minss: devolvem o 2º operando quando não ordenado.
inline float maxss(float a, float b) noexcept { return a > b ? a : b; }
inline float minss(float a, float b) noexcept { return a < b ? a : b; }

inline std::uint8_t satura_snorm(float v) noexcept {
    float x = (v + 1.0f) * 127.99500274658203f;
    x = x >= 0.0f ? minss(x, 255.0f) : 0.0f;
    return static_cast<std::uint8_t>(static_cast<std::int32_t>(x));
}

}  // namespace

float remap_3_trechos(float x) noexcept {
    constexpr float k09 = 0.8999999761581421f;
    if (!(x >= 0.5f)) return x * k09;
    if (!(x >= k09)) return (x - 0.5f) * 0.7500001192092896f + 0.44999998807907104f;
    return (x - k09) * 2.499999523162842f + 0.75f;
}

std::uint8_t lerp_inverso(float a, float b, float x, float* t) noexcept {
    const float d = b - a;
    if (!(std::fabs(d) >= kEps)) return 0;
    const float r = (x - a) / d;
    *t = r;
    return r >= 0.0f ? 1 : 0;
}

float div_segura(float a, float b) noexcept {
    if (b >= kEps) return a / b;
    if (!(std::fabs(a) >= kEps)) return 0.0f;
    return a >= 0.0f ? 1000000.0f : -1000000.0f;
}

float atan2_aprox(float y, float x) noexcept {
    constexpr float kPi2 = 1.5707963705062866f, kPi = 3.1415927410125732f;
    constexpr float k028 = 0.2800000011920929f;
    if (!(x < 0.0f || x > 0.0f)) {  // zero (ou NaN, como o ucomiss)
        if (y > 0.0f) return kPi2;
        if (!(y < 0.0f || y > 0.0f)) return 0.0f;
        return -kPi2;
    }
    const float r = y / x;
    if (!(std::fabs(r) >= 1.0f)) {
        float d = r * k028;
        d *= r;
        d += 1.0f;
        const float a = r / d;
        if (x >= 0.0f) return a;
        return y >= 0.0f ? a + kPi : a - kPi;
    }
    float d = r * r;
    d += k028;
    const float a = kPi2 - r / d;
    return y >= 0.0f ? a : a - kPi;
}

void raio_de_dois_pontos(float* out, const float* a, const float* b) noexcept {
    out[0] = a[0];
    out[1] = a[1];
    out[2] = a[2];
    const float dx = b[0] - a[0];
    const float dy = b[1] - a[1];
    const float dz = b[2] - a[2];
    out[3] = dx;
    out[4] = dy;
    out[5] = dz;
    const float len = std::sqrt(dy * dy + dx * dx + dz * dz);
    if (!(len > kEps)) {
        out[6] = 0.0f;
        return;
    }
    const float k = 1.0f / len;
    const float y = k * out[4];
    const float x = dx * k;
    const float z = k * out[5];
    out[4] = y;
    out[3] = x;
    out[5] = z;
    out[6] = len;
}

std::uint8_t* vec4_snorm_para_u8x4(std::uint8_t* out, const float* v) noexcept {
    const std::uint8_t a = satura_snorm(v[0]), b = satura_snorm(v[1]);
    const std::uint8_t c = satura_snorm(v[2]), d = satura_snorm(v[3]);
    out[0] = a;
    out[1] = b;
    out[2] = c;
    out[3] = d;
    return out;
}

std::int32_t pesos_u8_indice_max(const std::uint8_t* w) noexcept {
    constexpr float k = 0.003921568859368563f;  // 0x3b808081
    const float a = w[0] * k, b = w[1] * k, c = w[2] * k, d = w[3] * k;
    const float na = 1.0f - a, nb = 1.0f - b, nc = 1.0f - c, nd = 1.0f - d;
    const float dc = nd * nc;
    const float p0 = (na * nb) * dc;
    const float p1 = dc * (nb * a);
    const float p2 = (b * nc) * nd;
    const float p3 = nd * c;
    std::int32_t i = p1 > p0 ? 1 : 0;
    float m = maxss(p1, p0);
    if (p2 > m) i = 2;
    m = maxss(m, p2);
    if (p3 > m) i = 3;
    if (d > maxss(p3, m)) i = 4;
    return i;
}

void uv_escala_offset_de_retangulo(float* out, std::uint32_t larg, std::uint32_t alt,
                                   const std::int32_t* ret) noexcept {
    // memcpy: out (float) pode sobrepor ret (i32); a original relê a memória.
    const auto le = [ret](int i) {
        std::uint32_t v;
        std::memcpy(&v, ret + i, 4);
        return v;
    };
    const auto f = [](std::uint32_t v) {
        return static_cast<float>(static_cast<std::int32_t>(v));
    };
    const float sx = 1.0f / static_cast<float>(larg);
    out[0] = f(le(2) - le(0)) * sx;
    const float x0 = f(le(0));
    const float sy = 1.0f / static_cast<float>(alt);
    out[1] = x0 * sx;
    out[2] = f(le(3) - le(1)) * sy;
    out[3] = f(le(1)) * sy;
}

float atenuacao_radial(const float* p, const float* centro) noexcept {
    constexpr float kRaio = 160.0f;  // 0x14059f960 devolve a constante
    const float ini = maxss(kRaio - 5.0f, 0.0f);
    const float faixa = kRaio - ini;
    const float dx = p[0] - centro[0], dy = p[1] - centro[1], dz = p[2] - centro[2];
    const float d2 = dy * dy + dx * dx + dz * dz;
    if (d2 > kRaio * kRaio) return 0.0f;
    if (!(d2 > ini * ini)) return 1.0f;
    return 1.0f - (std::sqrt(d2) - ini) / faixa;
}

std::uint8_t fator_para_u8(const void* obj, float f, const float* p,
                           const float* centro) noexcept {
    std::uint32_t tipo;
    std::memcpy(&tipo, static_cast<const char*>(obj) + 4, 4);
    if (tipo - 7u <= 1u) f = atenuacao_radial(p, centro) * f;
    if (!(f >= kEps)) return 0;
    if (f >= 0.9999989867210388f) return 0xff;
    return static_cast<std::uint8_t>(round_f32_i32(f * 255.0f));
}

std::int32_t intensidade_direcional_u8(const float* p, const float* dir, const float* q) noexcept {
    float x = q[0] - p[0], y = q[1] - p[1], z = q[2] - p[2];
    const float len = std::sqrt(y * y + x * x + z * z);
    if (len > kEps) {
        const float k = 1.0f / len;
        x = k * x;
        y = k * y;
        z = k * z;
    }
    float d = y * dir[1] + x * dir[0] + z * dir[2];
    d *= d;
    d *= 255.0f;
    const std::int32_t i = round_f32_i32(d);
    if (i < 0) return 0;
    return i > 255 ? 255 : i;
}

float det3(float m0, float m1, float m2, float m3, float m4, float m5, float m6, float m7,
           float m8) noexcept {
    float r = m0 * m4 * m8 - m0 * m5 * m7;
    r += m1 * m5 * m6;
    r -= m1 * m3 * m8;
    r += m2 * m3 * m7;
    r -= m2 * m4 * m6;
    return r;
}

float mat4_det(const float* m) noexcept {
    float r = det3(m[5], m[6], m[7], m[9], m[10], m[11], m[13], m[14], m[15]) * m[0];
    r -= det3(m[4], m[6], m[7], m[8], m[10], m[11], m[12], m[14], m[15]) * m[1];
    r += det3(m[4], m[5], m[7], m[8], m[9], m[11], m[12], m[13], m[15]) * m[2];
    r -= det3(m[4], m[5], m[6], m[8], m[9], m[10], m[12], m[13], m[14]) * m[3];
    return r;
}

void mat4_adjunta(const float* m, float* out) noexcept {
    out[0] = det3(m[5], m[6], m[7], m[9], m[10], m[11], m[13], m[14], m[15]);
    out[1] = -det3(m[1], m[2], m[3], m[9], m[10], m[11], m[13], m[14], m[15]);
    out[2] = det3(m[1], m[2], m[3], m[5], m[6], m[7], m[13], m[14], m[15]);
    out[3] = -det3(m[1], m[2], m[3], m[5], m[6], m[7], m[9], m[10], m[11]);
    out[4] = -det3(m[4], m[6], m[7], m[8], m[10], m[11], m[12], m[14], m[15]);
    out[5] = det3(m[0], m[2], m[3], m[8], m[10], m[11], m[12], m[14], m[15]);
    out[6] = -det3(m[0], m[2], m[3], m[4], m[6], m[7], m[12], m[14], m[15]);
    out[7] = det3(m[0], m[2], m[3], m[4], m[6], m[7], m[8], m[10], m[11]);
    out[8] = det3(m[4], m[5], m[7], m[8], m[9], m[11], m[12], m[13], m[15]);
    out[9] = -det3(m[0], m[1], m[3], m[8], m[9], m[11], m[12], m[13], m[15]);
    out[10] = det3(m[0], m[1], m[3], m[4], m[5], m[7], m[12], m[13], m[15]);
    out[11] = -det3(m[0], m[1], m[3], m[4], m[5], m[7], m[8], m[9], m[11]);
    out[12] = -det3(m[4], m[5], m[6], m[8], m[9], m[10], m[12], m[13], m[14]);
    out[13] = det3(m[0], m[1], m[2], m[8], m[9], m[10], m[12], m[13], m[14]);
    out[14] = -det3(m[0], m[1], m[2], m[4], m[5], m[6], m[12], m[13], m[14]);
    out[15] = det3(m[0], m[1], m[2], m[4], m[5], m[6], m[8], m[9], m[10]);
}

float* mat3_mul(const float* a, float* out, const float* b) noexcept {
    // Transcrição da ordem de cargas/escritas (importa quando out sobrepõe a/b).
    float x0, x1, x2, x3, x4, x5, x6;
    x3 = a[1]; x4 = a[0]; x0 = x3 * b[3]; x2 = x4 * b[0]; x5 = a[2]; x1 = x5 * b[6];
    x2 += x0; x6 = a[3]; x0 = b[4]; x0 *= x3; x2 += x1; x1 = b[7]; x1 *= x5;
    out[0] = x2;
    x2 = b[1]; x2 *= x4; x2 += x0; x0 = b[2]; x0 *= x4; x4 = a[4]; x2 += x1; x1 = b[8];
    x1 *= x5; x5 = a[5];
    out[1] = x2;
    x2 = b[5]; x2 *= x3; x3 = x6; x3 *= b[1]; x2 += x0; x0 = x4; x0 *= b[3]; x2 += x1;
    x1 = x5; x1 *= b[6];
    out[2] = x2;
    x2 = x6; x2 *= b[0]; x6 *= b[2]; x2 += x0; x0 = x4; x0 *= b[4]; x4 *= b[5]; x2 += x1;
    x1 = x5; x1 *= b[7]; x3 += x0; x5 *= b[8]; x6 += x4; x4 = a[7]; x3 += x1;
    out[3] = x2;
    x0 = x4; x0 *= b[3]; x6 += x5; x5 = a[8];
    out[4] = x3;
    x1 = x5; x1 *= b[6];
    out[5] = x6;
    x6 = a[6]; x2 = x6; x3 = x6; x2 *= b[0]; x3 *= b[1]; x6 *= b[2]; x2 += x0; x0 = x4;
    x4 *= b[5]; x0 *= b[4]; x2 += x1; x1 = x5; x1 *= b[7]; x3 += x0;
    out[6] = x2;
    x3 += x1;
    out[7] = x3;
    x5 *= b[8]; x6 += x4; x6 += x5;
    out[8] = x6;
    return out;
}

float* mat4_inversa_rigida(float* out, const float* m) noexcept {
    // Transposta 3x3 (o w de cada linha sai como m[11], como nos shufps).
    float r[3][4];
    for (int c = 0; c < 3; c++) {
        r[c][0] = m[c];
        r[c][1] = m[4 + c];
        r[c][2] = m[8 + c];
        r[c][3] = m[11];
    }
    std::memcpy(out, r[0], 16);
    std::memcpy(out + 4, r[1], 16);
    float t[4];
    std::memcpy(t, m + 12, 16);  // lida depois das linhas 0 e 1 (sobreposição)
    std::memcpy(out + 8, r[2], 16);
    float n[4];
    for (int i = 0; i < 4; i++)
        n[i] = 0.0f - ((t[1] * out[4 + i] + t[0] * out[i]) + t[2] * out[8 + i]);
    std::memcpy(out + 12, n, 16);
    return out;
}

void mat4_ortho(float* out, float h, float aspecto, float zn, float zf, std::int32_t lh) noexcept {
    const float inv = 1.0f / (zf - zn);
    float sx = 1.0f / (h * aspecto);
    float sy = 1.0f / h;
    sy += sy;
    sx += sx;
    for (int i = 1; i < 15; i++) out[i] = 0.0f;
    out[15] = 1.0f;
    out[10] = -inv;
    out[5] = sy;
    out[0] = sx;
    out[14] = -(inv * zn);
    if (lh == 0) out[10] = inv;
}

void mat4_perspectiva(float* out, float fovy, float aspecto, float zn, float zf, std::int32_t lh,
                      TanfFn tanf_fn) noexcept {
    const float sy = 1.0f / tanf_fn(fovy * 0.5f);
    const float q = zf / (zf - zn);
    for (int i = 1; i < 16; i++) out[i] = 0.0f;
    out[11] = -1.0f;
    out[5] = sy;
    out[0] = sy / aspecto;
    out[10] = -q;
    out[14] = -(q * zn);
    if (lh == 0) {
        out[10] = q;
        out[11] = 1.0f;
    }
}

void mat4_look_at(float* out, const float* olho, const float* dir, const float* cima,
                  std::int32_t lh) noexcept {
    float fx = dir[0], fy = dir[1], fz = dir[2];
    if (lh == 0) {
        fx = -fx;
        fy = -fy;
        fz = -fz;
    }
    const float lf = std::sqrt(fx * fx + fy * fy + fz * fz);
    if (lf > kEps) {
        const float k = 1.0f / lf;
        fx *= k;
        fy *= k;
        fz *= k;
    }
    const float u0 = cima[0], u1 = cima[1], u2 = cima[2];
    float sx = u2 * fy - u1 * fz;
    float sy = u0 * fz - u2 * fx;
    float sz = u1 * fx - u0 * fy;
    const float ls = std::sqrt(sy * sy + sx * sx + sz * sz);
    if (ls > kEps) {
        const float k = 1.0f / ls;
        sx *= k;
        sy *= k;
        sz *= k;
    }
    const float ux = sy * fz - sz * fy;
    const float uy = sz * fx - fz * sx;
    const float uz = sx * fy - sy * fx;
    out[0] = sx;
    out[4] = sy;
    out[8] = sz;
    out[3] = 0.0f;
    out[7] = 0.0f;
    out[11] = 0.0f;
    out[1] = ux;
    out[5] = uy;
    out[2] = -fx;
    out[6] = -fy;
    out[9] = uz;
    out[10] = -fz;
    // o olho é relido depois de cada escrita (sobreposição).
    out[12] = -(sx * olho[0] + sy * olho[1] + sz * olho[2]);
    out[13] = -(uy * olho[1] + ux * olho[0] + uz * olho[2]);
    const float ox = olho[0], oz = olho[2], oy = olho[1];
    out[15] = 1.0f;
    out[14] = fx * ox + fy * oy + fz * oz;
}

void vec3_gira_eixo_angulo(const float* eixo, float ang, float* v, SinCosFn sincos) noexcept {
    float sc[2];
    sincos(ang * 0.5f, sc);
    const float q[4] = {sc[0] * eixo[0], sc[0] * eixo[1], sc[0] * eixo[2], sc[1]};
    float r[3];
    quat_rotaciona_vec3(q, r, v);
    std::memcpy(v, r, sizeof r);
}

}  // namespace d3priv
