// Phase 3 SWEEP-2: see include/d3priv/util_b.hpp. Compile with -ffp-contract=off.
// The order of the float operations and the read/write order follow the assembly.
#include "d3priv/util_b.hpp"

#include "d3priv/anim_c.hpp"  // acos_aprox (0x14017d510)
#include "d3priv/mov_a.hpp"   // quat_rotaciona_vec3 (0x14018c7b0)
#include "d3priv/rnd_b.hpp"   // rng_mwc (0x140189c10)

#include <emmintrin.h>

#include <cmath>
#include <cstddef>
#include <cstring>
#include <initializer_list>

namespace d3priv {
namespace {

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i16 = std::int16_t;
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

// minss / maxss: return the 2nd operand when unordered
float mins(float a, float b) noexcept { return a < b ? a : b; }
float maxs(float a, float b) noexcept { return a > b ? a : b; }
float clamp01(float x) noexcept { return x >= 0.0f ? mins(x, 1.0f) : 0.0f; }

constexpr float kEps = 1e-6f;
constexpr float k2m32 = 0x1p-32f;
float f_bits(u32 b) noexcept {
    float f;
    std::memcpy(&f, &b, 4);
    return f;
}
constexpr i64 kVert = 0x54;

}  // namespace

// ---- text / bits ----
std::int64_t i32_para_texto(char* out, u64 cap, i32 v) noexcept {
    const bool neg = v < 0;
    u32 m = neg ? 0u - static_cast<u32>(v) : static_cast<u32>(v);
    char d[10];
    int n = 0;
    do {
        d[n++] = static_cast<char>('0' + m % 10);
        m /= 10;
    } while (m);
    const int len = n + (neg ? 1 : 0);
    if (cap >= static_cast<u64>(len)) {
        char* o = out;
        if (neg) *o++ = '-';
        while (n) *o++ = d[--n];
    }
    return len;
}

bool bits_copia_para_buffer(void* b, u32 bitpos, u32 nbits, const u8* src) noexcept {
    if (bitpos + nbits > le<u32>(b, 8)) return false;
    auto dados = [b]() { return le<u8*>(b); };  // reread on each access
    const u32 off = bitpos & 7;
    const u8 masc = static_cast<u8>((1u << off) - 1);
    u32 idx = bitpos >> 3;
    const u32 cheios = nbits >> 3;
    if (cheios != 0) {
        if (off == 0) {
            for (u32 i = 0; i < cheios; i++) {
                const u8 v = *src++;
                dados()[idx] = v;
                idx++;
            }
        } else {
            for (u32 i = 0; i < cheios; i++) {
                const u8 v = *src++;
                dados()[idx] &= masc;
                dados()[idx] |= static_cast<u8>(v << off);
                idx++;
                dados()[idx] &= static_cast<u8>(~masc);
                dados()[idx] |= static_cast<u8>(v >> (8 - off));
            }
        }
    }
    const u32 resto = nbits & 7;
    if (resto != 0) {
        const u8 v = *src;
        const u8 t = static_cast<u8>(v << off);
        u8 d = dados()[idx];
        if (resto + off > 8) {
            dados()[idx] = static_cast<u8>(d & masc);
            dados()[idx] |= t;
            const u32 prox = idx + 1;
            dados()[prox] &= static_cast<u8>(0xffu << (resto + off - 8));
            dados()[prox] |= static_cast<u8>(v >> (8 - off));
        } else {
            const u8 mm = static_cast<u8>(static_cast<u8>(0xffu << (resto + off)) | masc);
            dados()[idx] = static_cast<u8>(d & mm);
            dados()[idx] |= static_cast<u8>(static_cast<u8>(~mm) & t);
        }
    }
    return true;
}

// ---- cloth ----
std::int32_t pano_normal_de_vertice(void* p, i32 i, float* out) noexcept {
    const i64 base = static_cast<i64>(i) * 32;
    auto soma = [p](i64 o, int c) {  // (a[c] + b[c]) of the vertex in o
        return F(p, o + 0xc88 + 4 * c) + F(p, o + 0xc7c + 4 * c);
    };
    const float cx = soma(base, 0) * 0.5f, cy = soma(base, 1) * 0.5f, cz = soma(base, 2) * 0.5f;
    const i32 n = le<i32>(p, 0x14);
    if (i == 0) {
        for (i32 k = 1; k < le<i32>(p, 0x14); k++) {
            const i64 o = static_cast<i64>(k) * 32;
            float x = soma(o, 0) * 0.5f - cx;
            float y = soma(o, 1) * 0.5f - cy;
            float z = soma(o, 2) * 0.5f - cz;
            W(out, 0, x);
            W(out, 4, y);
            W(out, 8, z);
            const float len = std::sqrt((x * x + y * y) + z * z);
            if (!(len > kEps)) continue;
            const float inv = 1.0f / len;
            x *= inv;
            y *= inv;
            z *= inv;
            W(out, 0, x);
            W(out, 4, y);
            W(out, 8, z);
            if (!(len >= 1e-4f)) continue;
            const float ponto = (y * F(p, 0x5c54) + x * F(p, 0x5c50)) + z * F(p, 0x5c58);
            if (!(ponto >= 0.0f)) {
                x = -x;
                y = -y;
                z = -z;
                W(out, 0, x);
                W(out, 4, y);
                W(out, 8, z);
            }
            W(p, 0x5c50, x);
            gr<u32>(p, 0x5c54, le<u32>(out, 4));
            gr<u32>(p, 0x5c58, le<u32>(out, 8));
            return 1;
        }
        return 0;
    }
    const i64 ant = base - 32, prox = base + 32;
    const float px = (F(p, ant + 0xc88) + F(p, ant + 0xc7c)) * 0.5f;
    if (i < n - 1) {
        float x = cx - px;
        const float py = (F(p, ant + 0xc8c) + F(p, ant + 0xc80)) * 0.5f;
        const float nx = soma(prox, 0) * 0.5f;
        float y = cy - py;
        const float pz = (F(p, ant + 0xc90) + F(p, ant + 0xc84)) * 0.5f;
        x += nx - cx;
        const float ny = soma(prox, 1) * 0.5f;
        float z = cz - pz;
        y += ny - cy;
        const float nz = soma(prox, 2) * 0.5f;
        W(out, 0, x);
        W(out, 4, y);
        z += nz - cz;
        W(out, 8, z);
        return 1;
    }
    const float x = cx - px;
    const float pz = (F(p, ant + 0xc90) + F(p, ant + 0xc84)) * 0.5f;
    const float py = (F(p, ant + 0xc8c) + F(p, ant + 0xc80)) * 0.5f;
    W(out, 0, x);
    W(out, 8, cz - pz);
    W(out, 4, cy - py);
    return 1;
}

void pano_area_normal(void* p, i32 i, float* out) noexcept {
    float t[3] = {0, 0, 0};  // the original does not initialize; only matters with n >= 2
    pano_normal_de_vertice(p, i, t);
    const i64 o = static_cast<i64>(i) * 32;
    const float ez = F(p, o + 0xc90) - F(p, o + 0xc84);
    const float ex = F(p, o + 0xc88) - F(p, o + 0xc7c);
    const float ey = F(p, o + 0xc8c) - F(p, o + 0xc80);
    const float len = std::sqrt((ey * ey + ex * ex) + ez * ez);
    float cz = ey * t[0] - ex * t[1];
    float cy = ex * t[2] - ez * t[0];
    float cx = ez * t[1] - ey * t[2];
    const float l2 = std::sqrt((cx * cx + cy * cy) + cz * cz);
    if (l2 > kEps) {
        const float inv = 1.0f / l2;
        cx *= inv;
        cy *= inv;
        cz *= inv;
    }
    const float m = len * 0.5f;
    cx *= m;
    cy *= m;
    cz *= m;
    W(out, 0, cx);
    W(out, 4, cy);
    W(out, 8, cz);
}

float pano_resolve_restricoes(void* p) noexcept {
    float soma = 0.0f;
    i32 n = le<i32>(p, 0x38);
    for (i32 k = 0; k < n; k++) {
        u8* par = desl(le<u8*>(p, 0x30), static_cast<i64>(k) * 0x18);
        u8* a = le<u8*>(par);
        u8* b = le<u8*>(par, 8);
        const float wa = F(a);
        if (!(wa >= kEps) && kEps > F(b)) continue;
        float dx = F(b, 4);
        const float dy0 = F(b, 8) - F(a, 8);
        float dz = F(b, 0xc) - F(a, 0xc);
        const float ax = F(a, 4);
        dx -= ax;
        float dy = dy0;
        const float len = std::sqrt((dy * dy + dx * dx) + dz * dz);
        float k_ = 0.0f;
        if (len >= kEps) {
            const float s = (wa + F(b)) * len;
            if (s > kEps) {
                k_ = (len - F(par, 0x10)) / s;
                dx *= k_;
                dy *= k_;
                dz *= k_;
                const float n1 = wa * dx + ax;
                const float n2 = wa * dy + F(a, 8);
                const float m3 = wa * dz;
                W(a, 4, n1);
                W(a, 8, n2);
                W(a, 0xc, m3 + F(a, 0xc));
                const float wb = F(b);
                const float b1 = F(b, 4);
                const float s2 = wb * dy;
                W(b, 4, b1 - wb * dx);
                W(b, 8, F(b, 8) - s2);
                W(b, 0xc, F(b, 0xc) - wb * dz);
                n = le<i32>(p, 0x38);
            }
        } else {
            const float rep = F(par, 0x10);
            k_ = rep * 0.5f;
            if (rep > kEps) {
                const float x5 = F(a, 0x1c), x7 = F(a, 0x20), x8 = F(a, 0x24);
                const float l = std::sqrt((x7 * x7 + x5 * x5) + x8 * x8);
                float ux = 0.0f, uy = 0.0f, uz = 0.001f;
                if (l > kEps) {
                    const float inv = 1.0f / l;
                    ux = inv * x5;
                    uy = inv * x7;
                    uz = inv * x8;
                }
                ux *= k_;
                uy *= k_;
                uz *= k_;
                W(a, 4, ux + ax);
                W(a, 8, uy + F(a, 8));
                W(a, 0xc, uz + F(a, 0xc));
                const float b1 = F(b, 4) - ux;
                const float b2 = F(b, 8) - uy;
                W(b, 4, b1);
                W(b, 8, b2);
                W(b, 0xc, F(b, 0xc) - uz);
            }
        }
        soma += k_;
    }
    return soma;
}

// ---- transform ----
float* transform_inverte(const float* t, float* out) noexcept {
    const float a = -F(t, 0), b = -F(t, 4), c = -F(t, 8), w = F(t, 0xc);
    W(out, 0, a);
    W(out, 8, c);
    W(out, 4, b);
    W(out, 0xc, w);
    const float pz = -F(t, 0x18), px = -F(t, 0x10), py = -F(t, 0x14);
    const float r5 = (pz * b - py * c) + px * w;
    const float r6 = (px * c - pz * a) + py * w;
    const float r4 = (py * a - px * b) + pz * w;
    const float r7 = (py * b + px * a) + pz * c;
    const float o4 = ((r4 * b - r6 * c) + a * r7) + r5 * w;
    const float o5 = ((r5 * c - r4 * a) + b * r7) + r6 * w;
    const float o6 = ((r6 * a - r5 * b) + c * r7) + r4 * w;
    W(out, 0x18, o6);
    W(out, 0x10, o4);
    W(out, 0x14, o5);
    return out;
}

float* transform_inverte_escala(const float* t, float* out) noexcept {
    const float inv = 1.0f / F(t, 0x1c);
    W(out, 0x1c, inv);
    const float a = -F(t, 0), b = -F(t, 4), c = -F(t, 8), w = F(t, 0xc);
    W(out, 0, a);
    W(out, 4, b);
    W(out, 8, c);
    W(out, 0xc, w);
    float v[3] = {-F(t, 0x10), -F(t, 0x14), -F(t, 0x18)};
    float r[3];
    quat_rotaciona_vec3(out, r, v);
    W(out, 0x18, inv * r[2]);
    W(out, 0x10, inv * r[0]);
    W(out, 0x14, inv * r[1]);
    return out;
}

void transform_desloca(const void* s, void* obj, const float* de, const float* para) noexcept {
    float r[3];
    for (int k = 0; k < 3; k++) r[k] = (F(obj, 4 + 4 * k) - F(de, 4 * k)) + F(para, 4 * k);
    for (int k = 0; k < 3; k++) W(obj, 4 + 4 * k, r[k]);
    for (int k = 0; k < 4; k++) gr<u32>(obj, 0x1c8 + 4 * k, le<u32>(s, 0x64 + 4 * k));
}

void transform_aplica(const void* s, void* obj, const float* de, const float* para,
                      const float* q) noexcept {
    float v[3], r[3];
    for (int k = 0; k < 3; k++) v[k] = F(obj, 4 + 4 * k) - F(de, 4 * k);
    quat_rotaciona_vec3(q, r, v);
    float o[3];
    for (int k = 0; k < 3; k++) o[k] = r[k] + F(para, 4 * k);
    for (int k = 0; k < 3; k++) W(obj, 4 + 4 * k, o[k]);
    for (int k = 0; k < 4; k++) gr<u32>(obj, 0x1c8 + 4 * k, le<u32>(s, 0x64 + 4 * k));
    float r2[3];
    quat_rotaciona_vec3(q, r2, reinterpret_cast<const float*>(desl(obj, 0x1a8)));
    W(obj, 0x1a8, r2[0]);
    W(obj, 0x1b0, r2[2]);
    W(obj, 0x1ac, r2[1]);
}

// ---- geometry ----
void segmento_prepara(void* p) noexcept {
    const float ax = F(p, 0x10);
    float dx = F(p, 0x1c) - ax;
    float dy = F(p, 0x20) - F(p, 0x14);
    float dz = F(p, 0x24) - F(p, 0x18);
    float len = std::sqrt((dy * dy + dx * dx) + dz * dz);
    if (len > kEps) {
        const float inv = 1.0f / len;
        dy *= inv;
        dx *= inv;
        dz *= inv;
    } else {
        len = 0.0f;
    }
    W(p, 0x2c, len);
    float ex = F(p, 0x5c) - ax;
    float ey = F(p, 0x60) - F(p, 0x14);
    float ez = F(p, 0x64) - F(p, 0x18);
    const float l2 = std::sqrt((ey * ey + ex * ex) + ez * ez);
    float guarda = 0.0f;
    if (l2 > kEps) {
        const float inv = 1.0f / l2;
        guarda = l2;
        ey *= inv;
        ex *= inv;
        ez *= inv;
    }
    const float ponto = (dx * ex + dy * ey) + dz * ez;
    W(p, 0x30, guarda);
    W(p, 0x34, acos_aprox(ponto));
}

std::int32_t raio_cruza_plano_eixo(const float* o, const float* d, const void* desc,
                                   float* alvo) noexcept {
    const u32 e = le<u16>(desc);
    if (e == 2) return 0;
    float x = F(o, 4 * e);
    const float den = x - F(d, 4 * e);
    if (!(std::fabs(den) >= kEps)) return 0;
    x -= F(desc, 4);
    const u32 ou = e ^ 1;
    const float dif = F(d, 4 * ou) - F(o, 4 * ou);
    x /= den;
    float lim = F(desc, 8);
    x *= dif;
    x += F(o, 4 * ou);
    if (x >= lim) lim = mins(F(desc, 0xc), x);
    if (!(std::fabs(F(alvo, 4 * ou) - lim) > 0.1f)) return 0;
    W(alvo, 4 * ou, lim);
    return 1;
}

std::int32_t alcance_predicado(const float* p, const float* q, float r,
                               const void* obj) noexcept {
    float raio = F(obj, 0x2f0);
    if (!(raio > 11.0f)) return 1;
    const float q0 = F(q, 0), p0 = F(p, 0);
    const float dx = q0 - p0, dy = F(q, 4) - F(p, 4);
    if (dy * dy + dx * dx > 900.0f) return 1;
    raio += r;
    const float ox = F(obj, 0x2e0), oy = F(obj, 0x2e4);
    const float x = ox - p0, y = oy - F(p, 4);
    raio += kEps;
    raio *= raio;
    if (!(y * y + x * x >= raio)) return 1;
    const float y2 = oy - F(q, 4), x2 = ox - q0;
    return raio > y2 * y2 + x2 * x2 ? 1 : 0;
}

std::int32_t no_vizinho_no_raio(const void* a, const void* b) noexcept {
    if (le<u32>(b, 4) == le<u32>(a, 0x30) && le<u32>(b) == le<u32>(a, 0x2c)) return 1;
    const u8* e = le<u8*>(a);
    if (kEps >= F(e, 0x2c)) return 0;
    const float x = F(a, 0x34) - F(b, 8);
    const float y = F(a, 0x38) - F(b, 0xc);
    return !(y * y + x * x >= F(a, 0x28)) ? 1 : 0;  // comiss/setb: NaN counts
}

std::int32_t triangulo_interseccao(const float* p0, const float* p1, const float* a,
                                   const float* b, const float* c, float* t,
                                   float* ponto) noexcept {
    W(t, 0, 1.0f);
    const float ax = F(a, 0), ay = F(a, 4), az = F(a, 8);
    const float e1x = F(b, 0) - ax, e1y = F(b, 4) - ay, e1z = F(b, 8) - az;
    const float e2x = F(c, 0) - ax, e2y = F(c, 4) - ay, e2z = F(c, 8) - az;
    float nx = e1y * e2z - e1z * e2y;
    float ny = e1z * e2x - e1x * e2z;
    float nz = e1x * e2y - e1y * e2x;
    const float l2 = (ny * ny + nx * nx) + nz * nz;
    if (!(l2 >= 1e-12f)) return 0;
    const float len = std::sqrt(l2);
    if (len > kEps) {
        const float inv = 1.0f / len;
        nx *= inv;
        ny *= inv;
        nz *= inv;
    }
    const float d0 = ((F(p0, 4) - ay) * ny + (F(p0, 0) - ax) * nx) + (F(p0, 8) - az) * nz;
    const float d1 = ((F(p1, 4) - ay) * ny + (F(p1, 0) - ax) * nx) + (F(p1, 8) - az) * nz;
    if (!(!(d0 > 0.0f) && d1 >= 0.0f)) {
        if (d1 > 0.0f) return 0;
        if (!(d0 >= 0.0f)) return 0;
    }
    const float den = d1 - d0;
    float s = 0.0f;
    if (std::fabs(den) > kEps) s = -(d0 / den);
    W(t, 0, s);
    float x = F(p1, 0) - F(p0, 0), y = F(p1, 4) - F(p0, 4), z = F(p1, 8) - F(p0, 8);
    x *= s;
    y *= s;
    z *= s;
    x += F(p0, 0);
    y += F(p0, 4);
    z += F(p0, 8);
    W(ponto, 0, x);
    W(ponto, 4, y);
    W(ponto, 8, z);
    return 1;
}

// ---- number / time / rng ----
double fracao_de_pontuacao(double x0, double x1, const void* s) noexcept {
    const double d38 = le<double>(s, 0x38);
    if (!(d38 < 0.0 || d38 > 0.0)) return 146.41000000000008;  // ucomisd/jne: 0 or NaN
    const double lim = x1 * 1000000.0;
    double a = le<double>(s, 0x10);
    if (a > lim)
        a = 1.0;
    else
        a /= lim;
    const double d28 = le<double>(s, 0x28);
    double b = le<double>(s, 0x30);
    double c = le<double>(s, 0x40);
    b /= d38;
    c /= d38;
    double r = 1.0;
    if (d28 < 0.0 || d28 > 0.0) {
        if (x0 < 0.0 || x0 > 0.0)
            r = d28 / x0;
        else
            r = 0.0;
    }
    r += 0.1;
    double v = 1.1 - c;
    v *= r;
    v *= 1.1 - b;
    v *= (1.1 - a) * 100.0;
    return v;
}

void media_incremental_u64(void* s, u64 v) noexcept {
    const u64 n = le<u64>(s, 0xd0) + 1;
    gr<u64>(s, 0xd0, n);
    const double m = le<double>(s, 0xd8);
    double x = static_cast<double>(v) - m;
    x /= static_cast<double>(n);
    x += m;
    gr<double>(s, 0xd8, x);
}

void oscilacao_cos(void* s, u32 i) noexcept {
    float x = static_cast<float>(i);
    float c = std::cos(x * f_bits(0x3f060a92u));
    x /= static_cast<float>(le<u32>(s, 4));
    c *= 1.0f - x;
    c *= -5.0f;
    W(s, 0xc, c);
}

void rect_reduz_40pct(void* out, const float* r) noexcept {
    gr<i32>(out, 0, _mm_cvttss_si32(_mm_set_ss(F(r, 0xc) * 0.4f)));
    gr<i32>(out, 4, _mm_cvttss_si32(_mm_set_ss(F(r, 0x10) * 0.4f)));
    const float y = F(r, 4) - F(r, 0x10);
    const float x = F(r, 0) - F(r, 0xc);
    W(out, 0xc, y);
    W(out, 8, x);
    for (int k = 0; k < 6; k++) gr<u32>(out, 0x18 + 4 * k, le<u32>(r, 4 * k));
}

void rect_desloca_por_direcao(const void* s, const float* r, u32 dir, float* o1,
                              float* o2) noexcept {
    constexpr float k = 1.25f;
    auto par = [](float* o, float x, float y) {
        W(o, 4, y);
        W(o, 0, x);
    };
    switch (dir) {
        case 0:
            par(o1, F(r, 0) - k, F(r, 4) + k);
            par(o2, F(r, 0) - k, F(r, 0x10) - k);
            break;
        case 1:
            par(o1, F(r, 0xc) + k, F(r, 4) + k);
            par(o2, F(r, 0xc) + k, F(r, 0x10) - k);
            break;
        case 2:
            par(o1, F(r, 0) + k, F(r, 4) - k);
            par(o2, F(r, 0xc) - k, F(r, 4) - k);
            break;
        case 3:
            par(o1, F(r, 0) + k, F(r, 0x10) + k);
            par(o2, F(r, 0xc) - k, F(r, 0x10) + k);
            break;
        default: break;
    }
    W(o1, 0, F(s, 0x18) + F(o1, 0));
    W(o1, 4, F(s, 0x1c) + F(o1, 4));
    const float x = F(o2, 0) + F(s, 0x18);
    const float y = F(o2, 4);
    W(o2, 0, x);
    W(o2, 4, y + F(s, 0x1c));
}

void temporizador_avanca(const void* p, i64 us, void* st, const void* cfg) noexcept {
    const u32 fl = le<u32>(cfg, 0x10);
    if (!(fl & 0x800)) return;
    if (us > 0) {
        const float v = (fl & 0x1000) ? F(cfg, 0x50) * F(p, 0x14) : F(p, 0x18);
        float t = static_cast<float>(us) * kEps;
        t *= v;
        t += F(st, 0xc);
        W(st, 0xc, t);
    }
    if (le<u8>(p, 0x10) != 0)
        W(st, 0xc, mins(F(st, 0xc), static_cast<float>(le<u32>(cfg, 0x4c))));
}

void temporizador_avanca_razao(const void* p, i64 us, const void* cfg, void* st) noexcept {
    const float teto = static_cast<float>(le<u32>(cfg, 0x38));
    const float div = static_cast<float>(le<u32>(cfg, 0x3c));
    if (!(div > 0.0f) || us <= 0) return;
    float v = teto / div;
    v *= F(p, 0x14);
    v *= static_cast<float>(us) * kEps;
    v += F(st, 8);
    W(st, 8, mins(v, teto));
}

float rng_faixa_flags(float base, float faixa, u32* r, const void* obj) noexcept {
    if (!obj) return static_cast<float>(rng_mwc(r)) * k2m32 * faixa + base;
    u32 fl = le<u32>(obj, 0x20);
    if (fl & 2) return base + faixa;
    if (fl & 4) return base;
    const float x = static_cast<float>(rng_mwc(r)) * k2m32 * faixa + base;
    fl = le<u32>(obj, 0x20);
    if (fl & 0x10) return base + faixa;
    if (fl & 8) return base;
    return x;
}

void rng_par_normalizado(u32* r, const float* t, float* ponto, float* normal) noexcept {
    const float a = static_cast<float>(rng_mwc(r));
    float u = a * k2m32;
    const float b = static_cast<float>(rng_mwc(r));
    float v = b * k2m32;
    if ((b + a) * k2m32 > 1.0f) {
        u = 1.0f - u;
        v = 1.0f - v;
    }
    const float w = (1.0f - u) - v;
    float o[3];
    for (int k = 0; k < 3; k++)
        o[k] = (u * F(t, 12 + 4 * k) + w * F(t, 4 * k)) + v * F(t, 24 + 4 * k);
    for (int k = 0; k < 3; k++) W(ponto, 4 * k, o[k]);
    const float e1z = F(t, 0x14) - F(t, 8), e1x = F(t, 0xc) - F(t, 0),
                e1y = F(t, 0x10) - F(t, 4), e2y = F(t, 0x1c) - F(t, 4),
                e2z = F(t, 0x20) - F(t, 8), e2x = F(t, 0x18) - F(t, 0);
    float nx = e1y * e2z - e1z * e2y;
    float nz = e1x * e2y - e1y * e2x;
    W(normal, 0, nx);
    float ny = e1z * e2x - e1x * e2z;
    W(normal, 8, nz);
    W(normal, 4, ny);
    const float len = std::sqrt((ny * ny + nx * nx) + nz * nz);
    if (len > kEps) {
        const float inv = 1.0f / len;
        nx *= inv;
        ny *= inv;
        nz *= inv;
        W(normal, 0, nx);
        W(normal, 4, ny);
        W(normal, 8, nz);
    }
}

// ---- image ----
namespace {
// saturated add of cor[0xc..0xe] into the pixel RGB (early read as in the asm)
void soma_rgb(u8* px, const void* cor) noexcept {
    auto sat = [](u32 s) { return static_cast<u8>(s < 0xff ? s : 0xff); };
    u32 atual = px[0];
    for (int c = 0; c < 3; c++) {
        const u32 s = atual + le<u8>(cor, 0xc + c);
        if (c < 2) atual = px[c + 1];
        px[c] = sat(s);
    }
}
}  // namespace

void imagem_soma_saturada_a(u8* img, float t, const void* cor) noexcept {
    const float t2 = t + t;
    const float lo = maxs(t2 - 1.0f, 0.0f);
    for (u32 lin = 0; lin < 6; lin++) {
        const float v = 1.0f - static_cast<float>(lin) * 0.2f;
        if (!(v >= lo) || v >= t2) continue;
        for (u32 col = 0; col < 22; col += 2) {
            for (u32 k = 0; k < 2; k++) {
                const u32 idx = lin * 22 + col + k;
                soma_rgb(img + idx * 4, cor);
                gr<u32>(img, static_cast<i64>(idx + 132) * 4, 1u);
            }
        }
    }
}

void imagem_soma_saturada_b(const void* s, u8* img, float t, const void* cor) noexcept {
    const float hi0 = 1.0f - t;
    const float hi = hi0 + hi0;
    const float lo = maxs(hi - 1.0f, 0.0f);
    const u8* cabeca = desl(s, 0x10);
    for (i64 i = 0; i < 0x94; i++) {
        i32 chave = static_cast<i32>(i) + 1;
        i64 px = i * 4 + 4, marca = i * 4 + 0x270;
        if (i == 0x93) {
            chave = 0x9a;
            px = 0x268;
            marca = 0x4d4;
        }
        const u8* no = le<const u8*>(cabeca);
        const u8* achado = cabeca;
        while (no) {
            if (le<i32>(no, 0x18) < chave) {
                no = le<const u8*>(no, 0x10);
            } else {
                achado = no;
                no = le<const u8*>(no, 8);
            }
        }
        float v = 0.0f;
        if (achado != cabeca && !(chave < le<i32>(achado, 0x18))) v = F(achado, 0x20);
        if (!(v > lo) || v >= hi) continue;
        soma_rgb(img + px, cor);
        gr<u32>(img, marca, 1u);
    }
}

// ---- ribbon ----
void fita_emite_vertices(const void* f, void* verts, const void* xf, float t) noexcept {
    i32 i = le<i32>(f, 0x48);
    if (i > le<i32>(f, 0x4c)) return;
    u8* v = desl(verts, static_cast<i64>(i) * kVert);
    do {
        const float esc = F(xf, 0x1c);
        const float v0 = F(v, 0), v1 = F(v, 4), v2 = F(v, 8);
        const float tmp[3] = {v0 * esc, v1 * esc, v2 * esc};
        float r[3];
        quat_rotaciona_vec3(static_cast<const float*>(xf), r, tmp);
        i++;
        float x = F(xf, 0x10) + r[0], y = r[1] + F(xf, 0x14), z = r[2] + F(xf, 0x18);
        x = (x - v0) * t + v0;
        y = (y - v1) * t + v1;
        z = (z - v2) * t + v2;
        W(v, 0, x);
        gr<u64>(v, 0x24, 0);
        W(v, 4, y);
        gr<u32>(v, 0x2c, 0);
        W(v, 8, z);
        v += kVert;
    } while (i <= le<i32>(f, 0x4c));
}

void fita_caixa_envolvente(const void* f, void* m) noexcept {
    constexpr float kMax = 3.4028234663852886e38f;
    float mn[3] = {kMax, kMax, kMax}, mx[3] = {-kMax, -kMax, -kMax};
    i64 n = le<i32>(f);
    i64 i = 0;
    if (n >= 4) {
        const u8* verts = le<const u8*>(m);
        const i64 grupos = (n - 4) / 4 + 1;
        for (i64 g = 0; g < grupos; g++) {
            const u8* p = verts + g * 4 * kVert;
            for (int c = 0; c < 3; c++) {
                // 1st vertex of the group: v is the 1st operand; the others: the accumulator
                mn[c] = mins(F(p, 4 * c), mn[c]);
                mx[c] = maxs(F(p, 4 * c), mx[c]);
                for (int k = 1; k < 4; k++) {
                    mn[c] = mins(mn[c], F(p, k * kVert + 4 * c));
                    mx[c] = maxs(mx[c], F(p, k * kVert + 4 * c));
                }
            }
        }
        i = grupos * 4;
    }
    if (i < n) {
        const u8* verts = le<const u8*>(m);
        for (; i < n; i++)
            for (int c = 0; c < 3; c++) {
                mn[c] = mins(mn[c], F(verts, i * kVert + 4 * c));
                mx[c] = maxs(mx[c], F(verts, i * kVert + 4 * c));
            }
    }
    const float cx = (mx[0] + mn[0]) * 0.5f;
    const float cy = (mn[1] + mx[1]) * 0.5f;
    const float cz = (mn[2] + mx[2]) * 0.5f;
    W(m, 0xc, cx);
    W(m, 0x10, cy);
    W(m, 0x14, cz);
    n = le<i32>(f);
    float maior = 0.0f;
    if (n > 0) {
        const u8* verts = le<const u8*>(m);
        for (i64 k = 0; k < n; k++) {
            const u8* p = verts + k * kVert;
            const float dy = cy - F(p, 4), dx = cx - F(p, 0), dz = cz - F(p, 8);
            maior = maxs((dy * dy + dx * dx) + dz * dz, maior);
        }
    }
    W(m, 0x18, std::sqrt(maior));
}

void fita_integra(const void* f, const void* m, float dt) noexcept {
    if (0.0f >= F(f, 0x10)) return;
    if (le<i32>(f, 4) <= 0) return;
    u8* verts = le<u8*>(m);
    constexpr float kMax = 3.4028234663852886e38f;
    const float terco = f_bits(0x3eaa7efau);
    i32 i = 0;
    do {
        const u8* face = desl(le<const u8*>(f, 8), static_cast<i64>(i) * 0x1c);
        float rx = F(f, 0x14), ry = F(f, 0x18), rz = F(f, 0x1c);
        u8* v0 = verts + static_cast<i64>(le<i32>(face, 0x10)) * kVert;
        u8* v1 = verts + static_cast<i64>(le<i32>(face, 0x14)) * kVert;
        u8* v2 = verts + static_cast<i64>(le<i32>(face, 0x18)) * kVert;
        const float vx0 = F(v0, 0x24);
        rx -= ((vx0 + F(v1, 0x24)) + F(v2, 0x24)) * terco;
        ry -= ((F(v1, 0x28) + F(v0, 0x28)) + F(v2, 0x28)) * terco;
        rz -= ((F(v1, 0x2c) + F(v0, 0x2c)) + F(v2, 0x2c)) * terco;
        const float len = std::sqrt((ry * ry + rx * rx) + rz * rz);
        if (!(len > kEps)) continue;
        const float inv = 1.0f / len;
        rx *= inv;
        ry *= inv;
        rz *= inv;
        if (len >= kMax) continue;
        float k = F(f, 0x10);
        float e = ry * F(face, 4);
        float z = rz * F(face, 8);
        k *= f_bits(0x3a9f40a3u);
        float esc = len * len;
        k += k;
        esc *= k;
        const float x = rx * F(face, 0);
        esc *= dt;
        rx *= esc;
        ry *= esc;
        e += x;
        rz *= esc;
        e += z;
        e = std::fabs(e);
        e *= F(face, 0xc);
        e *= terco;
        rx *= e;
        ry *= e;
        rz *= e;
        float s = F(v0, 0x30);
        const float n0x = s * rx + vx0;
        const float n0y = s * ry + F(v0, 0x28);
        const float n0z = s * rz + F(v0, 0x2c);
        W(v0, 0x24, n0x);
        W(v0, 0x28, n0y);
        W(v0, 0x2c, n0z);
        for (u8* v : {v1, v2}) {
            s = F(v, 0x30);
            const float nx = s * rx + F(v, 0x24);
            const float ny = s * ry + F(v, 0x28);
            const float nz = s * rz + F(v, 0x2c);
            W(v, 0x24, nx);
            W(v, 0x28, ny);
            W(v, 0x2c, nz);
        }
    } while (++i < le<i32>(f, 4));
}

void fita_tangentes(i32 nseg, const float* segs, i32 primeiro, i32 fim, void* verts) noexcept {
    struct Seg {
        float a[3], d[3], r, len;
    } s[16];
    for (i32 k = 0; k < nseg && k < 16; k++) {
        const u8* g = desl(segs, static_cast<i64>(k) * 0x1c);
        const float ax = F(g, 0), ay = F(g, 4), az = F(g, 8);
        float dx = F(g, 0xc) - ax, dy = F(g, 0x10) - ay, dz = F(g, 0x14) - az;
        float len = std::sqrt((dx * dx + dy * dy) + dz * dz);
        if (len > kEps) {
            const float inv = 1.0f / len;
            dx *= inv;
            dy *= inv;
            dz *= inv;
        } else {
            len = 0.0f;
        }
        s[k] = {{ax, ay, az}, {dx, dy, dz}, F(g, 0x18), len};
    }
    for (i64 i = primeiro; i < fim; i++) {
        u8* v = desl(verts, i * kVert);
        float px = F(v, 0), py = F(v, 4), pz = F(v, 8);
        const u8* pai = desl(verts, static_cast<i64>(le<i32>(v, 0x34)) * kVert);
        if (nseg > 0) {
            const float qx = F(pai, 0), qy = F(pai, 4), qz = F(pai, 8);
            for (i32 k = 0; k < nseg && k < 16; k++) {
                const Seg& g = s[k];
                const float h = ((qx - g.a[0]) * g.d[0] + (qy - g.a[1]) * g.d[1]) +
                                (qz - g.a[2]) * g.d[2];
                const float u = h >= 0.0f ? mins(g.len, h) : 0.0f;
                const float cx = g.d[0] * u + g.a[0], cy = g.d[1] * u + g.a[1],
                            cz = g.d[2] * u + g.a[2];
                float ex = qx - cx, ey = qy - cy, ez = qz - cz;
                float l2 = (ey * ey + ex * ex) + ez * ez;
                i32 bits;
                std::memcpy(&bits, &l2, 4);
                const float y = f_bits(0x5f3759dfu - static_cast<u32>(bits >> 1));
                l2 *= 0.5f;
                l2 *= y;
                l2 *= y;
                const float inv = (1.5f - l2) * y;
                ex *= inv;
                ey *= inv;
                ez *= inv;
                float t = ((py - cy) * ey + (px - cx) * ex) + (pz - cz) * ez;
                t -= g.r;
                if (!(t >= 0.0f)) {
                    px -= ex * t;
                    py -= ey * t;
                    pz -= ez * t;
                }
            }
        }
        W(v, 0, px);
        W(v, 4, py);
        W(v, 8, pz);
    }
}

namespace {
// one link (0x18): i32 a, b; float w, t1, t2, blend. d = B - A.
struct Elo {
    u8 *a, *b;
    float dx, dy, dz, w, fator;  // factor = 2w / (|d|^2 + w)
};
Elo le_elo(u8* verts, const u8* e) noexcept {
    Elo r;
    r.w = F(e, 8);
    r.a = verts + static_cast<i64>(le<i32>(e)) * kVert;
    r.b = verts + static_cast<i64>(le<i32>(e, 4)) * kVert;
    r.dx = F(r.b, 0) - F(r.a, 0);
    r.dy = F(r.b, 4) - F(r.a, 4);
    r.dz = F(r.b, 8) - F(r.a, 8);
    const float den = (r.dy * r.dy + r.dx * r.dx) + (r.dz * r.dz + r.w);
    r.fator = (r.w + r.w) / den;
    return r;
}
// passes 2 and 3: scales d by f and then applies t1 to A and -t2 to B
void aplica_elo(Elo& x, float f, float t1, float t2n) noexcept {
    x.dx *= f;
    x.dy *= f;
    x.dz *= f;
    const float ax = x.dx * t1 + F(x.a, 0);
    const float ay = t1 * x.dy + F(x.a, 4);
    const float az = t1 * x.dz + F(x.a, 8);
    W(x.a, 0, ax);
    W(x.a, 4, ay);
    W(x.a, 8, az);
    const float by = t2n * x.dy + F(x.b, 4);
    const float bx = x.dx * t2n + F(x.b, 0);
    const float bz = t2n * x.dz + F(x.b, 8);
    W(x.b, 4, by);
    W(x.b, 0, bx);
    W(x.b, 8, bz);
}
}  // namespace

void fita_gera_malha(const void* f, const void* m, float dt) noexcept {
    const float k1 = clamp01(F(f, 0x24)), k2 = clamp01(F(f, 0x28)), k3 = clamp01(F(f, 0x2c));
    auto verts = [m]() { return le<u8*>(m); };
    auto rigidez = [k1, k2](const u8* e) {
        const float mist = F(e, 0x14);
        return (1.0f - mist) * k1 + k2 * mist;
    };
    for (i32 i = 0; i < le<i32>(f, 0x44); i++) {
        const u8* e = desl(le<const u8*>(f, 0x48), static_cast<i64>(i) * 0x18);
        Elo x = le_elo(verts(), e);
        float s = (1.0f - x.fator) * rigidez(e);
        s *= dt * 60.0f;
        const float s1 = s * F(e, 0xc);
        const float s2 = -(s * F(e, 0x10));
        const float ax = x.dx * s1 + F(x.a, 0);
        const float ay0 = s1 * x.dy;
        const float az0 = s1 * x.dz;
        W(x.a, 0, ax);
        W(x.a, 4, ay0 + F(x.a, 4));
        W(x.a, 8, az0 + F(x.a, 8));
        const float bx = s2 * x.dx + F(x.b, 0);
        const float by = s2 * x.dy + F(x.b, 4);
        const float bz = s2 * x.dz + F(x.b, 8);
        W(x.b, 0, bx);
        W(x.b, 4, by);
        W(x.b, 8, bz);
    }
    if (k3 > 0.0f) {
        for (i32 i = 0; i < le<i32>(f, 0x50); i++) {
            const u8* e = desl(le<const u8*>(f, 0x58), static_cast<i64>(i) * 0x18);
            Elo x = le_elo(verts(), e);
            const float sobra = 1.0f - x.fator;
            if (sobra >= 0.0f) continue;
            const float t1 = F(e, 0xc);
            float s = k3 * sobra;
            const float t2n = -F(e, 0x10);
            s *= dt * 60.0f;
            aplica_elo(x, s, t1, t2n);
        }
    }
    for (i32 i = 0; i < le<i32>(f, 0x44); i++) {
        const u8* e = desl(le<const u8*>(f, 0x48), static_cast<i64>(i) * 0x18);
        Elo x = le_elo(verts(), e);
        const float t2n = -F(e, 0x10);
        const float t1 = F(e, 0xc);
        float s = (1.0f - x.fator) * rigidez(e);
        s *= dt * 60.0f;
        aplica_elo(x, s, t1, t2n);
    }
    fita_tangentes(le<i32>(f, 0x60), reinterpret_cast<const float*>(desl(f, 0x64)),
                   le<i32>(f, 0x40), le<i32>(f), verts());
    for (i32 p = 0; p < le<i32>(f, 0x224); p++) {
        const u8* pl = desl(f, 0x228 + static_cast<i64>(p) * 0x10);
        const float nx = F(pl, 0), ny = F(pl, 4), nz = F(pl, 8), d = F(pl, 0xc);
        for (i32 i = le<i32>(f, 0x40); i < le<i32>(f); i++) {
            u8* v = verts() + static_cast<i64>(i) * kVert;
            const float y = F(v, 4), x = F(v, 0), z = F(v, 8);
            const float h = (nx * x + ny * y) + (nz * z + d);
            if (h >= 0.01f) continue;
            const float s = 0.01f - h;
            W(v, 0, nx * s + x);
            gr<u32>(v, 0x50, 1u);
            W(v, 4, ny * s + y);
            W(v, 0x44, nx);
            W(v, 0x48, ny);
            W(v, 0x4c, nz);
            W(v, 8, nz * s + z);
        }
    }
}

// ---- audio ----
std::uint32_t envelope_por_amplitude(void* m, const float* in, float* out, u32 namostras, u32 n,
                                     const i32* idx) noexcept {
    const i32 nb = le<i32>(idx);
    if (n != static_cast<u32>(nb)) return 0x35;
    u8* ini = le<u8*>(m, 8);
    u8* fim = ini + static_cast<i64>(nb) * 0x5c;
    for (u32 s = 0; s < namostras; s++) {
        for (u8* b = ini; b != fim; b += 0x5c) {
            float x = F(in);
            if (x > 1.0f)
                x = f_bits(0x3f7fffefu);
            else if (!(x >= -1.0f))
                x = f_bits(0xbf7fffefu);
            if (!(1e-4f >= F(b, 0))) {
                const float ax = std::fabs(x);
                if (!(ax >= F(b, 4))) {
                    if (!(ax >= F(b, 8))) {
                        x *= F(b, 0x10);
                    } else {
                        const bool pos = x > 0.0f;
                        x *= F(b, 0x14);
                        if (pos)
                            x += F(b, 0x18);
                        else
                            x -= F(b, 0x18);
                    }
                }
            }
            x *= F(b, 0x50);
            in++;
            const float h1 = F(b, 0x3c), h0 = F(b, 0x38);
            float acc = h1 * F(b, 0x24);
            const float h3 = F(b, 0x44), h4 = F(b, 0x48);
            float wet = f_bits(0x3f79bee1u);
            float q = x * f_bits(0x3e5fc4c9u);
            q *= x;
            wet -= q;
            acc += F(b, 0x28) * F(b, 0x40);
            wet *= x;
            const float t0 = h0 * F(b, 0x20);
            wet *= F(b, 0x58);
            W(b, 0x40, h1);
            W(b, 0x3c, h0);
            W(b, 0x38, wet);
            float t1 = wet * F(b, 0x1c);
            W(b, 0x48, h3);
            t1 += t0;
            const float t2 = h3 * F(b, 0x2c);
            acc += t1;
            const float t3 = h4 * F(b, 0x30);
            acc -= t2;
            const float t4 = F(b, 0x34) * F(b, 0x4c);
            W(b, 0x4c, h4);
            acc -= t3;
            acc -= t4;
            W(b, 0x44, acc);
            W(out, 0, acc);
            out++;
        }
    }
    return 0;
}

// ---- animation ----
namespace {
float chave_no(const u8* no, const float* valores, u32 i) noexcept {  // 0x140587220
    const i64 o = static_cast<i64>(i) * 12;
    const i32 sel = le<i32>(no, 0x4c + o);
    if (sel == 0x11) return F(no, 0x54 + o);
    return F(valores, static_cast<i64>(sel) * 8);
}
i32 filho(const u8* no, u32 i) noexcept { return le<i32>(no, 8 + static_cast<i64>(i) * 4); }
}  // namespace

void curva_anim_avalia(i32 idx, const void* p, const float* valores, void* ctx, float val,
                       u32 anterior, float peso) noexcept {
    float x = val;
    while (idx >= 0) {
        const u8* no = desl(le<const u8*>(p, 0x38), static_cast<i64>(idx) * 0x12c);
        const i64 oe = static_cast<i64>(idx) * 0x1c;
        const i32 sel = le<i32>(no, 0x48);
        float v;
        if (sel != 0x11)
            v = F(valores, static_cast<i64>(sel) * 8);
        else
            v = F(le<const u8*>(ctx, 0x18), oe + 8);
        const u32 marca = le<u32>(no, 0x124);
        if (marca != 0xffffffffu) {
            peso = 1.0f;
            anterior = marca;
        }
        switch (le<u32>(no)) {
            case 1: {
                const u32 n = le<u32>(no, 4);
                const u32 lim = n - 2;
                u32 i = 0;
                if (lim != 0) {
                    do {
                        if (!(v > chave_no(no, valores, i + 1))) break;
                        i++;
                    } while (i < lim);
                }
                if (n <= 1) {
                    idx = filho(no, i);
                    x = 1.0f;
                    break;
                }
                const float r0 = chave_no(no, valores, i);
                float t = v - r0;
                t /= chave_no(no, valores, i + 1) - r0;
                if (!(t >= 0.0f)) {
                    idx = filho(no, i);
                    x = 1.0f;
                    break;
                }
                t = mins(t, 1.0f);
                if (!(t >= kEps)) {
                    idx = filho(no, i);
                    x = 1.0f;
                } else if (t > f_bits(0x3f7fffefu)) {
                    idx = filho(no, i + 1);
                    x = 1.0f;
                } else {
                    const float u = 1.0f - t;
                    curva_anim_avalia(filho(no, i), p, valores, ctx, u, anterior, u * peso);
                    idx = filho(no, i + 1);
                    peso *= t;
                    x = t;
                }
                break;
            }
            case 2:
            case 5: {
                const float r0 = chave_no(no, valores, 0);
                float t = v - r0;
                const float r1 = chave_no(no, valores, 1);
                idx = filho(no, 0);
                t /= r1 - r0;
                x = 1.0f;
                if (!(t >= 0.0f)) break;
                t = mins(t, 1.0f);
                if (!(t >= kEps)) break;
                const float u = 1.0f - t;
                curva_anim_avalia(idx, p, valores, ctx, u, anterior, u * peso);
                idx = filho(no, 1);
                peso *= t;
                x = t;
                break;
            }
            case 3: {
                const u8* e = desl(le<const u8*>(ctx, 0x18), oe);
                const u32 a = le<u32>(e, 0x14), b = le<u32>(e, 0x18);
                if (a == b) {
                    idx = filho(no, a);
                    x = 1.0f;
                    break;
                }
                const float frac = F(e, 8);
                curva_anim_avalia(filho(no, a), p, valores, ctx, 1.0f - v, anterior,
                                  (1.0f - frac) * peso);
                idx = filho(no, b);
                peso *= frac;
                x = v;
                break;
            }
            case 6: {
                curva_anim_avalia(filho(no, 0), p, valores, ctx, 1.0f, anterior, peso);
                const u32 n = le<u32>(no, 4);
                const u32 lim = n - 3;
                u32 i = 0;
                if (lim != 0) {
                    do {
                        if (!(v > chave_no(no, valores, i + 1))) break;
                        i++;
                    } while (i < lim);
                }
                idx = filho(no, i + 1);
                x = 0.0f;
                if (n - 1 <= 1) break;
                const float r0 = chave_no(no, valores, i);
                float t = v - r0;
                t /= chave_no(no, valores, i + 1) - r0;
                if (!(t >= 0.0f)) break;
                t = mins(t, 1.0f);
                x = t;
                if (!(t >= kEps)) break;
                if (t > f_bits(0x3f7fffefu)) {
                    idx = filho(no, i + 2);
                    break;
                }
                curva_anim_avalia(idx, p, valores, ctx, t, anterior, (1.0f - t) * peso);
                idx = filho(no, i + 2);
                peso *= t;
                break;
            }
            case 7:
                curva_anim_avalia(filho(no, 0), p, valores, ctx, 1.0f, anterior, peso);
                idx = filho(no, 1);
                x = 1.0f;
                break;
            default:  // type 4 or outside 1..7: nothing is written
                return;
        }
    }
    const u32 f = static_cast<u32>(idx) & 0x7fffffffu;
    const i32 j = le<i32>(le<const u8*>(p, 0x20), static_cast<i64>(f) * 36 + 0x14);
    if (j != -1 && static_cast<u32>(j) == anterior) {
        u8* a = le<u8*>(ctx, 0x38) + static_cast<i64>(j) * 40;
        W(a, 0, peso + F(a, 0));
        const u8* c = le<u8*>(ctx, 0x28) + static_cast<i64>(f) * 40;
        u8* a2 = le<u8*>(ctx, 0x38) + static_cast<i64>(j) * 40;
        W(a2, 4, peso * F(c, 4) + F(a2, 4));
    }
    gr<u32>(le<u8*>(ctx, 0x28), static_cast<i64>(f) * 40, 1u);
    W(le<u8*>(ctx, 0x28), static_cast<i64>(f) * 40 + 8, x);
}

namespace {
// index of the 1st key with quadro >= frame, from the hint (original's search)
i32 busca_chave(const u8* k, i64 passo, i32 n, i32 dica, i32 frame) noexcept {
    const i32 h = dica < n ? dica : n;
    i32 i = 0;
    if (le<i32>(k, h * passo) <= frame) i = h;
    i++;
    while (i < n && le<i32>(k, i * passo) < frame) i++;
    return i;
}
bool vale(const void* c, i64 o, i32 frame) noexcept {  // o: field of the inverse of dt
    return le<u32>(c, o) != 0 && frame >= le<i32>(c, o - 8) && frame <= le<i32>(c, o - 4);
}
// stores quadro0, (float)quadro0, quadro1, 1/(q1-q0)
void grava_intervalo(void* c, i64 base, const u8* k0, const u8* k1) noexcept {
    const i32 q0 = le<i32>(k0);
    const i32 dq = static_cast<i32>(le<u32>(k1) - static_cast<u32>(q0));
    gr<i32>(c, base + 4, q0);
    W(c, base, static_cast<float>(q0));
    gr<i32>(c, base + 8, le<i32>(k1));
    W(c, base + 0xc, 1.0f / static_cast<float>(dq));
}
void grava_quat(void* c, i64 o, const u8* k) noexcept {
    constexpr float m = 0x1.0002p-15f;  // 1/32767
    const float s0 = static_cast<float>(le<i16>(k, 4)), s1 = static_cast<float>(le<i16>(k, 6)),
                s2 = static_cast<float>(le<i16>(k, 8)), s3 = static_cast<float>(le<i16>(k, 10));
    W(c, o + 4, s1 * m);
    W(c, o + 8, s2 * m);
    W(c, o + 12, s3 * m);
    float soma = (s3 * s3 + s2 * s2) + (s1 * s1 + s0 * s0);
    soma *= f_bits(0x30800200u);
    const float inv = 1.0f / std::sqrt(soma);
    const float w0 = (s0 * m) * inv;
    W(c, o + 4, inv * F(c, o + 4));
    W(c, o + 8, inv * F(c, o + 8));
    W(c, o + 12, inv * F(c, o + 12));
    W(c, o, w0);
}
}  // namespace

void curva_anim_interpola(float* out, void* c, const void* tr, u32 j, float tempo,
                          i32 frame) noexcept {
    const u8* tc = le<const u8*>(tr, 0xc0);
    const u8* tb = le<const u8*>(tr, 0xb0);
    const u8* ta = le<const u8*>(tr, 0xa0);
    const i64 oj = static_cast<i64>(j) * 24;

    // position
    if (!vale(c, 0x10, frame)) {
        const i32 n = le<i32>(ta, oj) - 1;
        const u8* k = le<const u8*>(ta, oj + 0x10);
        const i32 i = busca_chave(k, 16, n, le<i32>(c), frame);
        const u8* k0 = k + (static_cast<i64>(i) - 1) * 16;
        const u8* k1 = k + static_cast<i64>(i) * 16;
        gr<i32>(c, 0, i - 1);
        grava_intervalo(c, 4, k0, k1);
        for (int m = 0; m < 3; m++) gr<u32>(c, 0x14 + 4 * m, le<u32>(k0, 4 + 4 * m));
        for (int m = 0; m < 3; m++) gr<u32>(c, 0x20 + 4 * m, le<u32>(k1, 4 + 4 * m));
    }
    {
        const float s = (tempo - F(c, 4)) * F(c, 0x10);
        const float a = 1.0f - s;
        const float x = a * F(c, 0x14) + s * F(c, 0x20);
        const float y = a * F(c, 0x18) + s * F(c, 0x24);
        const float z = a * F(c, 0x1c) + s * F(c, 0x28);
        W(out, 0x10, x);
        W(out, 0x18, z);
        W(out, 0x14, y);
    }
    // rotation
    if (!vale(c, 0x3c, frame)) {
        const i32 n = le<i32>(tb, oj) - 1;
        const u8* k = le<const u8*>(tb, oj + 0x10);
        const i32 i = busca_chave(k, 12, n, le<i32>(c, 0x2c), frame);
        const u8* k0 = k + (static_cast<i64>(i) - 1) * 12;
        const u8* k1 = k + static_cast<i64>(i) * 12;
        grava_intervalo(c, 0x30, k0, k1);
        grava_quat(c, 0x40, k0);
        grava_quat(c, 0x50, k1);
        gr<i32>(c, 0x2c, i - 1);
    }
    {
        const float s = (tempo - F(c, 0x30)) * F(c, 0x3c);
        const float a = 1.0f - s;
        float q[4];
        for (int m = 0; m < 4; m++) q[m] = a * F(c, 0x40 + 4 * m) + s * F(c, 0x50 + 4 * m);
        const float inv =
            1.0f / std::sqrt((q[1] * q[1] + q[0] * q[0]) + (q[2] * q[2] + q[3] * q[3]));
        W(out, 0xc, q[3] * inv);
        W(out, 0, q[0] * inv);
        W(out, 4, q[1] * inv);
        W(out, 8, q[2] * inv);
    }
    // scale
    if (!vale(c, 0x70, frame)) {
        const i32 n = le<i32>(tc, oj) - 1;
        const u8* k = le<const u8*>(tc, oj + 0x10);
        const i32 i = busca_chave(k, 8, n, le<i32>(c, 0x60), frame);
        const u8* k0 = k + (static_cast<i64>(i) - 1) * 8;
        const u8* k1 = k + static_cast<i64>(i) * 8;
        grava_intervalo(c, 0x64, k0, k1);
        gr<u32>(c, 0x74, le<u32>(k0, 4));
        gr<u32>(c, 0x78, le<u32>(k1, 4));
        gr<i32>(c, 0x60, i - 1);
    }
    const float s = (tempo - F(c, 0x64)) * F(c, 0x70);
    float x = (1.0f - s) * F(c, 0x74);
    x += s * F(c, 0x78);
    W(out, 0x1c, x >= 0.01f ? mins(x, 100.0f) : 0.01f);
}

}  // namespace d3priv
