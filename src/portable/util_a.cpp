// Fase 3 SWEEP-1: ver include/d3priv/util_a.hpp. Compilar com -ffp-contract=off.
#include "d3priv/util_a.hpp"

#include "d3priv/col_b.hpp"  // ret2d_largura / ret2d_altura
#include "d3priv/rnd_b.hpp"  // rng_mwc

#include <emmintrin.h>

#include <cmath>
#include <cstring>

namespace d3priv {
namespace {

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i32 = std::int32_t;
using i64 = std::int64_t;

template <class T>
T le(const void* p, std::size_t o = 0) noexcept {
    T v;
    std::memcpy(&v, static_cast<const char*>(p) + o, sizeof v);
    return v;
}
template <class T>
void gr(void* p, std::size_t o, T v) noexcept {
    std::memcpy(static_cast<char*>(p) + o, &v, sizeof v);
}
template <class T>
T bits(u64 v) noexcept {
    T r;
    std::memcpy(&r, &v, sizeof r);
    return r;
}

u32 rot(u32 x, int k) noexcept { return (x << k) | (x >> (32 - k)); }

// rng -> float em [0,1]: (float)u32 * 2^-32
float rng_f(u32* r) noexcept { return static_cast<float>(rng_mwc(r)); }
constexpr float k2m32 = 0x1p-32f;

// minss / maxss: devolvem o 2o operando quando nao ordenado
template <class T>
T mins(T a, T b) noexcept { return a < b ? a : b; }
template <class T>
T maxs(T a, T b) noexcept { return a > b ? a : b; }

float clamp01(float x) noexcept { return x >= 0.0f ? mins(x, 1.0f) : 0.0f; }

u64 fmix64(u64 x) noexcept {
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdull;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ull;
    return x ^ (x >> 33);
}
u64 combina(u64 seed, u64 v) noexcept {
    return seed ^ (v + 0x9e3779b9ull + (seed << 6) + (seed >> 2));
}

// Nucleo de hashlittle/hashlittle2 (Bob Jenkins, dominio publico). Em x86
// little-endian os caminhos alinhado e desalinhado dao o mesmo valor.
void lookup3(const u8* k, std::size_t len, u32& a, u32& b, u32& c) noexcept {
    while (len > 12) {
        a += le<u32>(k);
        b += le<u32>(k, 4);
        c += le<u32>(k, 8);
        a -= c; a ^= rot(c, 4); c += b;
        b -= a; b ^= rot(a, 6); a += c;
        c -= b; c ^= rot(b, 8); b += a;
        a -= c; a ^= rot(c, 16); c += b;
        b -= a; b ^= rot(a, 19); a += c;
        c -= b; c ^= rot(b, 4); b += a;
        len -= 12;
        k += 12;
    }
    if (len == 0) return;
    u8 t[12] = {};
    std::memcpy(t, k, len);
    a += le<u32>(t);
    b += le<u32>(t, 4);
    c += le<u32>(t, 8);
    c ^= b; c -= rot(b, 14);
    a ^= c; a -= rot(c, 11);
    b ^= a; b -= rot(a, 25);
    c ^= b; c -= rot(b, 16);
    a ^= c; a -= rot(c, 4);
    b ^= a; b -= rot(a, 14);
    c ^= b; c -= rot(b, 24);
}

void mix2(u32& a, u32& b, u32& c) noexcept {
    a -= b; a -= c; a ^= c >> 13;
    b -= c; b -= a; b ^= a << 8;
    c -= a; c -= b; c ^= b >> 13;
    a -= b; a -= c; a ^= c >> 12;
    b -= c; b -= a; b ^= a << 16;
    c -= a; c -= b; c ^= b >> 5;
    a -= b; a -= c; a ^= c >> 3;
    b -= c; b -= a; b ^= a << 10;
    c -= a; c -= b; c ^= b >> 15;
}

u32 mt_torce(u32 cur, u32 prox, u32 m) noexcept {
    const u32 y = ((cur ^ prox) & 0x7fffffffu) ^ cur;
    return ((y & 1) ? 0x9908b0dfu : 0u) ^ m ^ (y >> 1);
}

// 0x14059b870
float atenua_pot(i32 v) noexcept {
    if (v <= -10000) return 0.0f;
    if (v >= 0) return 1.0f;
    return std::pow(10.0f, static_cast<float>(v) * bits<float>(0x3a03126f));  // 0.0005f
}

}  // namespace

u32 hash_fnv1a_8(const u8* p) noexcept {
    u32 h = 0x811c9dc5u;
    for (int i = 0; i < 8; i++) h = (h ^ p[i]) * 0x01000193u;
    return h;
}

u32 hash_jenkins_lookup2(const u8* k, u32 len, u32 init) noexcept {
    u32 a = 0x9e3779b9u, b = 0x9e3779b9u, c = init, n = len;
    while (n >= 12) {
        a += le<u32>(k);
        b += le<u32>(k, 4);
        c += le<u32>(k, 8);
        mix2(a, b, c);
        k += 12;
        n -= 12;
    }
    c += n;  // a original soma o RESTO (n < 12), nao o comprimento total como no lookup2
    u8 t[12] = {};
    std::memcpy(t, k, n);
    a += le<u32>(t);
    b += le<u32>(t, 4);
    c += le<u32>(t, 8) << 8;  // o byte baixo de c e do comprimento
    mix2(a, b, c);
    return c;
}

void hash_lookup3_2(const void* k, std::size_t len, u32* pc, u32* pb) noexcept {
    u32 a = 0xdeadbeefu + static_cast<u32>(len) + *pc, b = a, c = a + *pb;
    lookup3(static_cast<const u8*>(k), len, a, b, c);
    *pc = c;
    *pb = b;
}

u32 hash_lookup3_le(const void* k, std::size_t len, u32 init) noexcept {
    u32 a = 0xdeadbeefu + static_cast<u32>(len) + init, b = a, c = a;
    lookup3(static_cast<const u8*>(k), len, a, b, c);
    return c;
}

u32 mt19937_next(u32* s) noexcept {
    u32* const w = s + 1;  // atual [0,624), proximo [624,1248)
    u32 idx = s[0];
    if (idx == 624) {
        for (int i = 0; i < 624; i++) w[624 + i] = mt_torce(w[i], w[i + 1], w[397 + i]);
        idx = s[0];
    } else if (idx >= 1248) {
        for (int i = 0; i < 227; i++) w[i] = mt_torce(w[624 + i], w[625 + i], w[1021 + i]);
        for (int i = 227; i < 623; i++) w[i] = mt_torce(w[624 + i], w[625 + i], w[i - 227]);
        w[623] = mt_torce(w[1247], w[0], w[396]);
        idx = 0;
        s[0] = 0;
    }
    u32 y = w[idx];
    s[0] = idx + 1;
    y ^= s[1249] & (y >> 11);
    y ^= (y & 0xff3a58adu) << 7;
    y ^= (y & 0xffffdf8cu) << 15;
    return y ^ (y >> 18);
}

u64 hash_combina_chave(const void* k) noexcept {
    u64 h = fmix64(le<u32>(k, 0x18)) + 0x9e3779b9ull;
    h = combina(h, fmix64(le<u32>(k, 0x1c)));
    h = combina(h, fmix64(le<u32>(k, 0x28)));
    return combina(h, fmix64(le<u64>(k, 0x20)));
}

u64 hash_par_u64_u8(const void* p) noexcept {
    return combina(fmix64(le<u64>(p)), fmix64(le<u8>(p, 8)));
}

bool base64_codifica(char* out, u64* outlen, const u8* in, u64 n) noexcept {
    static const char t[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    if (*outlen < ((n + 2) / 3) << 2) return false;
    *outlen = 0;
    auto poe = [&](char c) {
        out[*outlen] = c;
        ++*outlen;
    };
    for (u64 q = n / 3; q; q--, in += 3) {
        const u32 v = (u32{in[0]} << 16) | (u32{in[1]} << 8) | in[2];
        poe(t[v >> 18]);
        poe(t[(v >> 12) & 63]);
        poe(t[(v >> 6) & 63]);
        poe(t[v & 63]);
    }
    if (n % 3 == 1) {
        const u32 v = u32{in[0]} << 16;
        poe(t[v >> 18]);
        poe(t[(v >> 12) & 63]);
        poe('=');
        poe('=');
    } else if (n % 3 == 2) {
        const u32 v = ((u32{in[0]} << 8) | in[1]) << 8;
        poe(t[v >> 18]);
        poe(t[(v >> 12) & 63]);
        poe(t[(v >> 6) & 63]);
        poe('=');
    }
    return true;
}

u32 cor_premultiplica_rgba(const u8* p) noexcept {
    const u32 r = p[0], g = p[1], b = p[2], a = p[3];
    if (a == 255) return (g << 8) | (b << 16) | r;
    u32 x = (a * b * 0x10203u) & 0xff0000ffu;
    x |= (a * r * 0x10203u) >> 16;
    return (x >> 8) | (((a * g * 0x10203u) >> 24) << 8);
}

u8* cor_hsv_para_rgb(u8* out, double h, double s, double v) noexcept {
    const double h6 = h * bits<double>(0x3fee8ec8966a768full);  // ~3 / (float)pi
    const double c = s * v;
    const double x = (1.0 - std::fabs(std::fmod(h6, 2.0) - 1.0)) * c;
    double r = 0, g = 0, b = 0;
    if (h6 >= 0.0 && h6 < 1.0) { r = c; g = x; }
    else if (h6 >= 1.0 && h6 < 2.0) { r = x; g = c; }
    else if (h6 >= 2.0 && h6 < 3.0) { g = c; b = x; }
    else if (h6 >= 3.0 && h6 < 4.0) { g = x; b = c; }
    else if (h6 >= 4.0 && h6 < 5.0) { r = x; b = c; }
    else if (h6 >= 5.0 && h6 <= 6.0) { r = c; b = x; }
    const double m = v - c;
    const double k = static_cast<double>(0.01f);
    out[3] = 0xff;
    out[0] = static_cast<u8>(_mm_cvttsd_si32(_mm_set_sd((m + r) * 255.0 + k)));
    out[1] = static_cast<u8>(_mm_cvttsd_si32(_mm_set_sd((m + g) * 255.0 + k)));
    out[2] = static_cast<u8>(_mm_cvttsd_si32(_mm_set_sd((m + b) * 255.0 + k)));
    return out;
}

float curva_amostra_aleatoria(const void* c, u32* rs) noexcept {
    const float r = rng_f(rs);
    const i32 tipo = le<i32>(c, 0xc);
    float x = r * k2m32;
    switch (tipo) {
        case 0: return x;
        case 1: return clamp01(r * r * 0x1p-64f);
        case 2: {
            x -= 0.5f;
            const float q = x * x + x * x;
            return clamp01(x >= 0.0f ? q + 0.5f : 0.5f - q);
        }
        case 3: return clamp01(1.0f - r * r * 0x1p-64f);
        case 4: {
            x -= 0.5f;
            const float q = x * x + x * x;
            return clamp01(x >= 0.0f ? 1.0f - q : q);
        }
        case 5: return clamp01(1.0f - std::sqrt(x));
        case 6: {
            x -= 0.5f;
            const float q = std::sqrt(std::fabs(x) + std::fabs(x)) * 0.5f;
            return clamp01(x >= 0.0f ? 1.0f - q : q);
        }
        case 7: return clamp01(std::sqrt(x));
        case 8: {
            x -= 0.5f;
            const float q = std::sqrt(std::fabs(x) + std::fabs(x)) * 0.5f;
            return clamp01(x >= 0.0f ? q + 0.5f : 0.5f - q);
        }
        default: return 0.0f;
    }
}

float rng_base_mais_faixa(u32* r, float base, float faixa) noexcept {
    if (!(faixa < 0.0f || faixa > 0.0f)) return base;  // zero ou NaN: nao consome
    return rng_f(r) * k2m32 * faixa + base;
}

void rng_faixa_por_flag(float* out, const void* f, u32* r) noexcept {
    if (le<u8>(f, 0x30) & 0x10) {
        const float mx = le<float>(f, 0x28), mn = le<float>(f, 0x20);
        *out = rng_f(r) * k2m32 * (mx - mn) + mn;
    } else {
        *out = rng_f(r) * bits<float>(0x30c90fd9);  // 2pi / 2^32
    }
}

float rng_raio_anel(u32* r, float a, float b) noexcept {
    const float soma = a + b;
    if (!(soma >= bits<float>(0x358637bd))) return 0.0f;
    float q = a / soma;
    q *= q;
    const float t = 1.0f - q;
    if (t < 0.0f || t > 0.0f) q = rng_f(r) * k2m32 * t + q;
    return std::sqrt(q) * soma;
}

float fmod_positivo_float(float x, float m) noexcept {
    const i32 n = _mm_cvttss_si32(_mm_set_ss(x / m));
    float v = x - static_cast<float>(n) * m;
    if (!(v >= 0.0f)) v += m;
    return v;
}

u64 tempo_hmsc_para_unidades(float escala, const float* t) noexcept {
    const float seg = t[3] * bits<float>(0x3c23d70a) + t[2];
    const float hm = t[1] * 60.0f + t[0] * 3600.0f;
    return static_cast<u64>(_mm_cvttss_si64(_mm_set_ss((seg + hm) * escala)));
}

float curva_atenuacao(float x, const void* c) noexcept {
    const u32 tipo = le<u32>(c);
    if (tipo == 0) return 1.0f;
    const float fim = le<float>(c, 0xc);
    if (x > fim) return 0.0f;
    const float ini = le<float>(c, 8);
    if (!(x > ini)) return 1.0f;
    switch (tipo) {
        case 1: return 1.0f / ((x - ini) * le<float>(c, 4) / ini + 1.0f);
        case 2: return 1.0f - (x - ini) / (fim - ini);
        case 3: {
            const float v = (x - ini) * -50.0f / (fim - ini) * 100.0f;
            return atenua_pot(_mm_cvttss_si32(_mm_set_ss(v)));
        }
        default: return 1.0f;
    }
}

void spline_catmull_rom(const void* s, i32 out_i, i32 seg, float t) noexcept {
    const char* const pts = le<const char*>(s, 0x30);
    const i32 ult = static_cast<i32>(le<u32>(s, 4) - 1u);
    i32 i0 = static_cast<i32>(static_cast<u32>(seg) - 1u);
    i32 i2 = static_cast<i32>(static_cast<u32>(seg) + 1u);
    i32 i3 = static_cast<i32>(static_cast<u32>(seg) + 2u);
    if (i0 < 0) i0 = 0;
    if (ult < i2) i2 = ult;
    if (ult < i3) i3 = ult;
    const float t2 = t * t, t3 = t2 * t, dois = t2 + t2;
    const float w0 = (dois - t3 - t) * 0.5f;
    const float w1 = (t3 * 3.0f - t2 * 5.0f) * 0.5f + 1.0f;
    const float w2 = dois - t3 * 3.0f * 0.5f + t * 0.5f;
    const float w3 = (t3 - t2) * 0.5f;
    char* const out = le<char*>(s, 0x28) + (static_cast<std::ptrdiff_t>(out_i) << 5);
    const char* const p0 = pts + std::ptrdiff_t{24} * i0;
    const char* const p1 = pts + std::ptrdiff_t{24} * seg;
    const char* const p2 = pts + std::ptrdiff_t{24} * i2;
    const char* const p3 = pts + std::ptrdiff_t{24} * i3;
    auto comp = [&](int k) {
        const std::size_t o = 4u * static_cast<unsigned>(k);
        return (w1 * le<float>(p1, o) + w0 * le<float>(p0, o)) +
               (w3 * le<float>(p3, o) + w2 * le<float>(p2, o));
    };
    const float a = comp(0), b = comp(1), c = comp(2);
    gr(out, 4, b);
    gr(out, 0, a);
    gr(out, 8, c);
    const float d = comp(3), e = comp(4), f = comp(5);
    gr(out, 12, d);
    gr(out, 20, f);
    gr(out, 16, e);
}

void quat_de_vetor(float* q, const float* v) noexcept {
    const float x = v[0], y = v[1], z = v[2];
    const float len = std::sqrt(y * y + x * x + z * z);
    const float eps = bits<float>(0x358637bd);
    auto poe = [&](float a, float b, float c, float d) {
        q[0] = a; q[1] = b; q[2] = c; q[3] = d;
    };
    if (!(len > eps)) return poe(0, 0, 0, 1);
    const float inv = 1.0f / len;
    const float nx = inv * x, nz = inv * z, ny = inv * y;
    if (nx > bits<float>(0x3f7fbe77)) return poe(0, 0, 0, 1);    // 0.999f
    if (!(nx >= bits<float>(0xbf7fbe77))) return poe(1, 0, 0, 0);
    float a = -nz, b = ny;
    const float s = nx + nx + 2.0f;
    q[0] = 0;
    if (s >= eps) {
        const float r = std::sqrt(s);
        const float ir = 1.0f / r;
        q[1] = a * ir;
        q[2] = b * ir;
        q[3] = r * 0.5f;
        return;
    }
    const float m = std::sqrt(a * a + b * b);
    if (m > eps) {
        const float i = 1.0f / m;
        a *= i;
        b *= i;
    }
    q[1] = a;
    q[2] = b;
    q[3] = 0;
}

i32 limita_alcance_2d(void* c, const u64* de, const float* centro, u64* para, float* p) noexcept {
    const float raio = le<float>(c, 0x5c);
    const float eps = bits<float>(0x358637bd);
    if (!(raio >= eps)) return 1;
    const float dx = p[0] - centro[0], dy = p[1] - centro[1];
    const float d = std::sqrt(dy * dy + dx * dx);
    if (!(d > eps)) return 1;
    const float usado = le<float>(c, 0x80);
    const float resto = raio - usado;
    if (!(d > resto)) {
        gr(c, 0x80, usado + d);
        return 1;
    }
    const float dz = p[2] - centro[2];
    const float k = resto / d;
    const float z = dz * k + centro[2];
    const float x = k * dx + centro[0];
    const float y = k * dy + centro[1];
    gr(p, 8, z);
    gr(p, 0, x);
    gr(p, 4, y);
    gr(p, 8, le<u32>(centro, 8));
    gr(para, 0, le<u64>(de));
    gr(c, 0x80, le<u32>(c, 0x5c));
    return 0;
}

i32 segmento_cruza_triangulo_2d(const float* a, const float* b, const float* c, const float* d,
                                float* t) noexcept {
    const float bx = b[0], by = b[1], dy = d[1], cy = c[1], dx = d[0], ax = a[0], ay = a[1];
    const float cx = c[0];
    const float s1 = (ax - dx) * (by - dy) - (bx - dx) * (ay - dy);
    const float s2 = (ax - cx) * (by - cy) - (bx - cx) * (ay - cy);
    if (s2 * s1 >= 0.0f) return 0;
    const float s3 = (cx - ax) * (dy - ay) - (cy - ay) * (dx - ax);
    const float s4 = s3 + s2 - s1;
    if (s4 * s3 >= 0.0f) return 0;
    *t = s3 / (s3 - s4);
    return 1;
}

float dist2_ponto_projetado(const float* a, const float* b, const float* c, const float* p,
                            const float* n) noexcept {
    const float bz = b[2];
    const float dz = a[2] - bz;
    float t = 0.0f;
    if (std::fabs(dz) > bits<float>(0x358637bd)) t = (c[2] - bz) / dz;
    const float z = dz * t + bz;
    const float y = (a[1] - b[1]) * t + b[1];
    const float x = (a[0] - b[0]) * t + b[0];
    const float nx = n[0], ny = n[1], nz = n[2];
    const float k = (y - p[1]) * ny + (x - p[0]) * nx + (z - p[2]) * nz;
    const float ez = z - (nz * k + p[2]);
    const float ex = x - (nx * k + p[0]);
    const float ey = y - (ny * k + p[1]);
    return ey * ey + ex * ex + ez * ez;
}

void rect_normaliza(float* out, const float* r, const float* ref) noexcept {
    const float w = ret2d_largura(ref);
    const float h = ret2d_altura(ref);
    const float a = r[0] - ref[0];
    const float iy = 1.0f / h, ix = 1.0f / w;
    out[0] = a * ix;
    out[2] = (r[2] - ref[0]) * ix;
    out[1] = (r[1] - ref[1]) * iy;
    out[3] = (r[3] - ref[1]) * iy;
}

i32 rect_ou_circulo_contem(const void* m, const float* p) noexcept {
    float r[4];
    std::memcpy(r, static_cast<const char*>(m) + 0xc80, sizeof r);
    if (le<u32>(m, 0x12108) != 0) {
        const float h = ret2d_altura(r);
        const float cy = (r[3] + r[1]) * 0.5f - p[1];
        const float cx = (r[2] + r[0]) * 0.5f - p[0];
        return !(cy * cy + cx * cx > h * h * 0.25f);  // NaN conta como dentro
    }
    const float x = p[0];
    if (!(x >= r[0]) || x > r[2]) return 0;
    const float y = p[1];
    if (!(y >= r[1]) || y > r[3]) return 0;
    return 1;
}

void mapa_transforma_ponto(const void* m, const float* in, float* out) noexcept {
    float r[4];
    std::memcpy(r, static_cast<const char*>(m) + 0xc70, sizeof r);
    const float x = in[0], y = in[1];
    const float o1 = x * le<float>(m, 0x120bc) + le<float>(m, 0x120d4) +
                     y * le<float>(m, 0x120c8) + (ret2d_altura(r) * 0.5f + r[1]);
    const float o0 = le<float>(m, 0x120b8) * x + le<float>(m, 0x120d0) +
                     le<float>(m, 0x120c4) * y + (ret2d_largura(r) * 0.5f + r[0]);
    out[1] = o1;
    out[0] = o0;
}

void aabb_centro_de_lista(float* out, const void* l) noexcept {
    const float big = bits<float>(0x7f7fffff);
    float mn[3] = {big, big, big}, mx[3] = {-big, -big, -big};
    for (const char* no = le<const char*>(l, 8); no; no = le<const char*>(no, 0x10)) {
        const char* const it = le<const char*>(no);
        for (int k = 0; k < 3; k++) {
            const float v = le<float>(it, 4u + 4u * static_cast<unsigned>(k));
            mn[k] = mins(v, mn[k]);
            mx[k] = maxs(v, mx[k]);
        }
    }
    const float cx = (mn[0] + mx[0]) * 0.5f;
    const float cy = (mx[1] + mn[1]) * 0.5f;
    const float cz = (mx[2] + mn[2]) * 0.5f;
    out[0] = cx;
    out[1] = cy;
    out[2] = cz;
    float maior = 0.0f;
    for (const char* no = le<const char*>(l, 8); no; no = le<const char*>(no, 0x10)) {
        const char* const it = le<const char*>(no);
        const float dy = cy - le<float>(it, 8);
        const float dx = cx - le<float>(it, 4);
        const float dz = cz - le<float>(it, 12);
        maior = maxs(dy * dy + dx * dx + dz * dz, maior);
    }
    out[3] = std::sqrt(maior);
}

void media_movel_insere(void* m, const double* v) noexcept {
    const i32 cap = le<i32>(m);
    double* const buf = le<double*>(m, 8);
    const i32 idx = le<i32>(m, 4) % cap;
    gr(buf, static_cast<std::size_t>(static_cast<std::ptrdiff_t>(idx) * 8), le<u64>(v));
    const i32 n = static_cast<i32>(le<u32>(m, 4) + 1u);
    gr(m, 4, n);
    const i32 c2 = le<i32>(m);
    const i32 cnt = n <= c2 ? n : c2;
    // Somas em 4 vias como o laco SSE original: (v0+v2) + (v1+v3), depois a cauda.
    double via[4] = {0.0, 0.0, 0.0, 0.0};
    i32 i = 0;
    if (cnt >= 4)
        for (; i < cnt - cnt % 4; i++) via[i & 3] += buf[i];
    double soma = (via[0] + via[2]) + (via[1] + via[3]);
    for (; i < cnt; i++) soma += buf[i];
    gr(m, 0x10, soma / static_cast<double>(cnt));
}

void media_incremental(void* a, const i64* v) noexcept {
    gr(a, 8, le<u64>(a, 8) + 1u);
    const double x = static_cast<double>(le<i64>(v));
    const u64 n = le<u64>(a, 8);
    const double med = le<double>(a);
    gr(a, 0, (x - med) / static_cast<double>(n) + med);
}

void estatistica_acumula(void* s, i64 v, u32 peso) noexcept {
    const double med = le<double>(s, 0xe8);
    const u64 n = le<u64>(s, 0xe0) + 1u;
    const double x = static_cast<double>(v);
    gr(s, 0xe0, n);
    gr(s, 0xe8, (x - med) / static_cast<double>(n) + med);
    if (n == 1) {
        gr(s, 0xf0, x);
        gr(s, 0xf8, x);
    } else {
        const double mn = le<double>(s, 0xf0), mx = le<double>(s, 0xf8);
        gr(s, 0xf0, mins(mn, x));
        gr(s, 0xf8, maxs(mx, x));
    }
    if (v > 1000) gr(s, 0x7c, le<u32>(s, 0x7c) + peso);
    if (v > 5000) gr(s, 0x80, le<u32>(s, 0x80) + peso);
    if (v > 10000) gr(s, 0x84, le<u32>(s, 0x84) + peso);
}

double media_ponderada_taxa(const void* c, const void* d) noexcept {
    const u32 b = le<u32>(c, 0x40);
    if (b == 0) return 0.0;
    const u32 a = le<u32>(c, 0x38);
    if (a == 0) return 0.0;
    const double fc = le<u32>(c, 0x44), fa = a, fb = b;
    return fc / fb * le<double>(d, 0x10) + fc / fa * le<double>(d, 8) +
           fc * le<double>(d, 0x18) * 0x1p-30;
}

}  // namespace d3priv
