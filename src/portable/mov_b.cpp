// Contract and provenance: d3priv/mov_b.hpp. Comparisons reproduce COMISS:
//   jae = (a >= b); jb = !(a >= b); ja = (a > b); jbe = !(a > b).

#include "d3priv/mov_b.hpp"
#include "d3priv/math_anim.hpp"

#include <cmath>
#include <cstdint>
#include <cstring>

#ifdef __clang__
#  pragma STDC FP_CONTRACT OFF
#elif defined(__GNUC__)
#  pragma GCC optimize("fp-contract=off")
#endif

namespace d3priv {
namespace {

constexpr float kEps = 9.999999747378752e-05f;   // 0x14120b96c
constexpr float kEpsLen = 9.999999974752427e-07f;  // 0x140fcd918
constexpr float kLimite = 100000.0f;             // 0x140fe8948

// 32-bit copy without going through an FP register (MOV eax)
inline void copia(float* d, const float* s) noexcept {
    std::uint32_t u;
    std::memcpy(&u, s, 4);
    std::memcpy(d, &u, 4);
}

}  // namespace

float* transform_compoe(const float* a, float* out, const float* b) noexcept {
    // Part 1: position = rot(a.q, a.s * b.p) + a.p
    {
        const float s = a[7];
        const float py = s * b[5], px = s * b[4], pz = s * b[6];
        const float x = a[0], y = a[1], z = a[2], w = a[3];
        const float t0 = (y * pz - z * py) + w * px;
        const float t1 = (z * px - x * pz) + w * py;
        const float t2 = (x * py - y * px) + w * pz;
        const float d = (y * py + x * px) + z * pz;
        const float ox = ((t2 * y - t1 * z) + x * d) + (t0 * w + a[4]);
        const float oy = ((t0 * z - t2 * x) + y * d) + (t1 * w + a[5]);
        const float oz = ((t1 * x - t0 * y) + z * d) + (t2 * w + a[6]);
        out[4] = ox;
        out[5] = oy;
        out[6] = oz;
    }
    // Part 2: rotation. Rereads a and b AFTER the writes above (same as the original).
    const float w = a[3], bw = b[3];
    const float x = a[0], y = a[1], z = a[2];
    const float bz = b[2], bx = b[0], by = b[1];
    const float rw = ((w * bw - bx * x) - by * y) - z * bz;
    const float rx = ((y * bz - z * by) + x * bw) + bx * w;
    const float rz = ((x * by - bx * y) + bw * z) + w * bz;
    const float ry = ((bx * z - x * bz) + bw * y) + w * by;
    out[3] = rw;
    out[0] = rx;
    out[2] = rz;
    out[1] = ry;
    out[7] = b[7] * a[7];
    return out;
}

void transform_interpola(const float* a, const float* b, float t, float* out) noexcept {
    // 0x14018b8f0: sign of a from the dot product, then nlerp
    float tmp[4];
    quat_dot_sinal(a, b, tmp);
    quat_nlerp(tmp, b, t, out);

    const float px = (b[4] - a[4]) * t + a[4];
    const float py = (b[5] - a[5]) * t + a[5];
    const float pz = (b[6] - a[6]) * t + a[6];
    out[4] = px;
    out[5] = py;
    out[6] = pz;
    out[7] = (b[7] - a[7]) * t + a[7];
}

void transform_para_mat4(const float* t, float* out) noexcept {
    const float x = t[0], y = t[1], z = t[2], w = t[3];
    const float wy = w * y, wx = w * x, wz = w * z;
    const float xz = z * x, xy = y * x, yz = z * y;
    float zz = z * z;
    zz = zz + zz;
    float yy = y * y;
    yy = yy + yy;
    float xx = x * x;
    xx = xx + xx;
    const float s = t[7];
    out[3] = 0.0f;
    const float s2 = s + s;
    out[0] = (1.0f - (yy + zz)) * s;
    out[1] = (wz + xy) * s2;
    out[4] = (xy - wz) * s2;
    out[2] = (xz - wy) * s2;
    const float m5 = (1.0f - (zz + xx)) * t[7];  // rereads the scale
    out[7] = 0.0f;
    out[8] = (wy + xz) * s2;
    out[5] = m5;
    out[6] = (wx + yz) * s2;
    out[9] = (yz - wx) * s2;
    const float m10 = (1.0f - (yy + xx)) * t[7];
    out[11] = 0.0f;
    out[10] = m10;
    copia(out + 12, t + 4);
    copia(out + 13, t + 5);
    copia(out + 14, t + 6);
    out[15] = 1.0f;
}

// r[i][j] = (a[i0]*b[0j] + a[i1]*b[1j]) + (a[i2]*b[2j] + a[i3]*b[3j]).
// The original loads part of b into a register before writing and rereads the
// rest from memory; each read below stays on the same side of each write.
float* mat4_mul(const float* a, float* out, const float* b) noexcept {
    auto soma = [](float alto, float baixo) { return alto + baixo; };

    // row 0
    const float a0 = a[0], a1 = a[1], a2 = a[2], a3 = a[3];
    const float a4 = a[4];
    const float b3 = b[3], b7 = b[7], b9 = b[9], b10 = b[10];
    const float b11 = b[11], b13 = b[13], b14 = b[14], b15 = b[15];
    const float r0 = soma(a3 * b[12] + a2 * b[8], a0 * b[0] + a1 * b[4]);
    const float p1 = a0 * b[1];
    out[0] = r0;
    const float r1 = soma(a3 * b13 + a2 * b9, p1 + a1 * b[5]);
    const float p2 = a0 * b[2];
    out[1] = r1;
    const float r2 = soma(a3 * b14 + a2 * b10, p2 + a1 * b[6]);
    const float a6 = a[6], a5 = a[5];
    out[2] = r2;

    // row 1
    const float r3 = soma(a3 * b15 + a2 * b11, a0 * b3 + a1 * b7);
    const float a7 = a[7];
    const float q0 = a6 * b[8], q1 = a4 * b[0];
    out[3] = r3;
    const float r4 = soma(a7 * b[12] + q0, q1 + a5 * b[4]);
    const float p5 = a4 * b[1] + a5 * b[5];
    out[4] = r4;
    const float r5 = soma(a7 * b13 + a6 * b9, p5);
    const float p6 = a4 * b[2] + a5 * b[6];
    const float a10 = a[10];
    const float r6 = soma(a7 * b14 + a6 * b10, p6);
    const float r7 = soma(a7 * b15 + a6 * b11, a4 * b3 + a5 * b7);
    out[5] = r5;

    // row 2
    const float a9 = a[9];
    const float q4 = a9 * b[4];
    const float a8 = a[8];
    out[6] = r6;
    const float q8 = a8 * b[0];
    out[7] = r7;
    const float a11 = a[11];
    const float r8 = soma(a11 * b[12] + a10 * b[8], q8 + q4);
    const float p9 = a8 * b[1] + a9 * b[5];
    out[8] = r8;
    const float r9 = soma(a11 * b13 + a10 * b9, p9);
    const float p10 = a8 * b[2];
    out[9] = r9;
    const float r10 = soma(a11 * b14 + a10 * b10, p10 + a9 * b[6]);
    out[10] = r10;

    // row 3
    const float a14 = a[14];
    const float s8 = a14 * b[8];
    const float a13 = a[13], a12 = a[12];
    const float r11 = soma(a11 * b15 + a10 * b11, a8 * b3 + a9 * b7);
    const float s0 = a12 * b[0];
    out[11] = r11;
    const float a15 = a[15];
    const float r12 = soma(a15 * b[12] + s8, s0 + a13 * b[4]);
    const float p13 = a12 * b[1] + a13 * b[5];
    out[12] = r12;
    const float r13 = soma(a15 * b13 + a14 * b9, p13);
    const float r14 = soma(a15 * b14 + a14 * b10, a12 * b[2] + a13 * b[6]);
    const float r15 = soma(a15 * b15 + a14 * b11, a12 * b3 + a13 * b7);
    out[13] = r13;
    out[14] = r14;
    out[15] = r15;
    return out;
}

int segmento_triangulo(const float* raio, const float* tri, float* t) noexcept {
    const float v0x = tri[0], v0y = tri[1], v0z = tri[2];
    const float e1x = tri[3] - v0x, e1y = tri[4] - v0y, e1z = tri[5] - v0z;
    const float e2x = tri[6] - v0x, e2y = tri[7] - v0y, e2z = tri[8] - v0z;
    const float dx = raio[3], dy = raio[4], dz = raio[5];

    const float px = e2z * dy - e2y * dz;
    const float py = e2x * dz - e2z * dx;
    const float pz = e2y * dx - e2x * dy;
    const float det = (py * e1y + px * e1x) + pz * e1z;
    if (!(std::fabs(det) >= kEps)) return 0;

    const float sx = raio[0] - v0x, sz = raio[2] - v0z, sy = raio[1] - v0y;
    const float inv = 1.0f / det;
    const float u = ((sy * py + sx * px) + sz * pz) * inv;
    if (!(u >= -kEps)) return 0;
    const float um = kEps + 1.0f;
    if (u > um) return 0;

    const float qx = sy * e1z - sz * e1y;
    const float qy = sz * e1x - sx * e1z;
    const float qz = sx * e1y - sy * e1x;
    const float v = ((qx * dx + qy * dy) + qz * dz) * inv;
    if (!(v >= -kEps)) return 0;
    if (v + u > um) return 0;

    const float d = ((qy * e2y + qx * e2x) + qz * e2z) * inv;
    *t = d;
    return d > -kEps ? 1 : 0;
}

int raio_triangulo_ponto(const float* raio, const float* tri, float* t, float* ponto) noexcept {
    if (!segmento_triangulo(raio, tri, t)) return 0;
    const float lim = kEps + raio[6];
    const float d = *t;
    if (d >= lim) return 0;
    if (ponto) {
        const float x = d * raio[3] + raio[0];
        const float y = d * raio[4] + raio[1];
        const float z = d * raio[5] + raio[2];
        ponto[0] = x;
        ponto[1] = y;
        ponto[2] = z;
    }
    return 1;
}

int raio_circulo_2d(const float* raio, const float* circ, float* t) noexcept {
    const float dx = circ[0] - raio[0], dy = circ[1] - raio[1];
    const float r2 = circ[2] * circ[2];
    const float proj = dy * raio[3] + dx * raio[2];
    const float d2 = dy * dy + dx * dx;
    if (!(proj >= 0.0f) && d2 > r2) return 0;
    const float h = d2 - proj * proj;
    if (h > r2) return 0;
    const float sq = std::sqrt(r2 - h);
    float r = d2 > r2 ? proj - sq : sq + proj;
    r = r > 0.0f ? r : 0.0f;  // MAXSS r, 0
    *t = r;
    return 1;
}

int esfera_uniao(const float* ctx, float* out, const float* s1, const float* s2) noexcept {
    const float s2x = s2[0], s1x = s1[0];
    const float s1y = s1[1], s1z = s1[2];
    float dx = s2x - s1x, dy = s2[1] - s1y, dz = s2[2] - s1z;
    float len = std::sqrt((dy * dy + dx * dx) + dz * dz);
    if (len > kEpsLen) {
        const float inv = 1.0f / len;
        dx = dx * inv;
        dy = dy * inv;
        dz = dz * inv;
    } else {
        len = 0.0f;
    }
    const float r2 = s2[3], r1 = s1[3];
    float x, r;
    if (r1 > r2 + len) {  // s1 contains s2
        out[0] = x = s1x;
        copia(out + 1, s1 + 1);
        copia(out + 2, s1 + 2);
        r = s1[3];
    } else if (r2 > r1 + len) {  // s2 contains s1
        out[0] = x = s2x;
        copia(out + 1, s2 + 1);
        copia(out + 2, s2 + 2);
        r = s2[3];
    } else {
        const float ym = (s1y + s2[1]) * 0.5f;
        const float zm = (s1z + s2[2]) * 0.5f;
        const float xm = (s1x + s2x) * 0.5f;
        out[1] = ym;
        out[0] = xm;
        out[2] = zm;
        const float dr = s2[3] - s1[3];  // rereads after the writes
        x = (dr * dx) * 0.5f + xm;
        const float y = (dr * dy) * 0.5f + ym;
        const float z = (dr * dz) * 0.5f + zm;
        out[0] = x;
        out[1] = y;
        out[2] = z;
        r = ((s1[3] + s2[3]) + len) * 0.5f;
    }
    out[3] = r;
    r = r + ctx[24];
    out[3] = r;
    if (std::fabs(x) >= kLimite) return 0;
    return !(std::fabs(r) >= kLimite) ? 1 : 0;
}

// ---- leaves over game structs ----
namespace {

inline std::uint32_t campo_u32(const void* o, std::size_t off) noexcept {
    std::uint32_t v;
    std::memcpy(&v, static_cast<const unsigned char*>(o) + off, 4);
    return v;
}
inline float campo_f32(const void* o, std::size_t off) noexcept {
    float v;
    std::memcpy(&v, static_cast<const unsigned char*>(o) + off, 4);
    return v;
}
template <class T>
inline void campo_grava(void* o, std::size_t off, T v) noexcept {
    std::memcpy(static_cast<unsigned char*>(o) + off, &v, sizeof v);
}

}  // namespace

void flag_liga_0x100000(void* obj) noexcept {
    campo_grava(obj, 0x244, campo_u32(obj, 0x244) | 0x100000u);
}

int ragdoll_predicado_5b1310(const void* obj) noexcept {
    if (campo_u32(obj, 0x309c) != 0 || campo_u32(obj, 0x3098) != 0) return 1;
    const float f = campo_f32(obj, 0x3074);
    if (!(f < 0.0f || f > 0.0f)) return 1;  // ucomiss + je: equal or unordered
    return (campo_u32(obj, 0x30a0) != 0 || campo_u32(obj, 0x308c) != 0) ? 1 : 0;
}

int ragdoll_get_3098(const void* obj) noexcept {
    return static_cast<int>(campo_u32(obj, 0x3098));
}

void campo_set_clamp01(void* obj, float t) noexcept {
    float x = 0.0f;
    if (t >= 0.0f) x = t < 1.0f ? t : 1.0f;
    campo_grava(obj, 0x20, x * campo_f32(obj, 0x24));
}

void aplica_queda_y(const float* dt, const void* p, void* alvo) noexcept {
    const float d = campo_f32(dt, 0);
    if (!(d > kEpsLen)) return;
    const float q = (campo_f32(p, 0xdc) * 1.2000000476837158f) * d;  // 0x14104dec0
    campo_grava(alvo, 0x18, campo_f32(alvo, 0x18) - q);
}

int filtro_evento_3c6060(const void* a, const void* b) noexcept {
    if (campo_u32(a, 0) != campo_u32(b, 0)) return 0;
    const float t = campo_f32(b, 4);
    if (t > kEpsLen) {
        const float ini = campo_f32(a, 0x1c);
        if (!(t >= ini)) return 0;
        if ((campo_u32(a, 0x28) & 1u) && t > ini + campo_f32(a, 0x20)) return 0;
    }
    return campo_u32(b, 8) == campo_u32(a, 0x24) ? 1 : 0;
}

}  // namespace d3priv
