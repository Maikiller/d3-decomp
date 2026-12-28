// Fase 3 ANIM-2. Ver include/d3priv/anim_b.hpp. Ordem de leitura/escrita da
// original preservada; a ordem das somas também (não reassociar).

#include "d3priv/anim_b.hpp"

#include "d3priv/math_anim.hpp"

#include <cstring>

namespace d3priv {
namespace {

inline float lerp(const float* a, const float* b, float t, int i) noexcept {
    return (b[i] - a[i]) * t + a[i];
}

// lê os 4 campos antes de escrever
inline void lerp4(const float* a, const float* b, float t, float* out, int i) noexcept {
    const float v0 = lerp(a, b, t, i), v1 = lerp(a, b, t, i + 1);
    const float v2 = lerp(a, b, t, i + 2), v3 = lerp(a, b, t, i + 3);
    out[i] = v0;
    out[i + 1] = v1;
    out[i + 2] = v2;
    out[i + 3] = v3;
}

struct Pos {
    float x, y, z;
};

// Partes comuns de rot(q, p): t0..t2 = cross(q, p) + w*p, d = dot(q, p).
struct Rot {
    float x, y, z, w, t0, t1, t2, d;
    Rot(const float* q, float px, float py, float pz) noexcept
        : x(q[0]), y(q[1]), z(q[2]), w(q[3]),
          t0((y * pz - z * py) + w * px),
          t1((z * px - x * pz) + w * py),
          t2((x * py - y * px) + w * pz),
          d((y * py + x * px) + z * pz) {}
};

// Rotação out = tf.q * in.q. Todas as leituras antes da 1ª escrita.
inline void compoe_quat(const float* a, float* out, const float* b) noexcept {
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
}

// Posição na ordem de somas de 4a6e20/4bf380: (cross + tf.pos) + (v*d + t*w).
inline Pos rot_move(const float* tf, const float* p) noexcept {
    const float py = p[1], px = p[0], pz = p[2];
    const Rot r(tf, px, py, pz);
    Pos o;
    o.x = ((r.t2 * r.y - r.t1 * r.z) + tf[4]) + (r.x * r.d + r.t0 * r.w);
    o.y = ((r.t0 * r.z - r.t2 * r.x) + r.y * r.d) + (r.t1 * r.w + tf[5]);
    o.z = ((r.t1 * r.x - r.t0 * r.y) + r.z * r.d) + (r.t2 * r.w + tf[6]);
    return o;
}

}  // namespace

void pose_lerp_a(const float* a, const float* b, float t, float* out) noexcept {
    const float v0 = lerp(a, b, t, 0), v1 = lerp(a, b, t, 1), v2 = lerp(a, b, t, 2);
    out[1] = v1;
    out[0] = v0;
    out[2] = v2;
    out[3] = lerp(a, b, t, 3);
    out[4] = lerp(a, b, t, 4);
    lerp4(a, b, t, out, 5);
    lerp4(a, b, t, out, 9);
    lerp4(a, b, t, out, 13);
}

void pose_lerp_b(const float* a, const float* b, float t, float* out) noexcept {
    for (int i = 4; i < 8; i++) out[i] = lerp(a, b, t, i);
    lerp4(a, b, t, out, 0);
    for (int k = 0; k < 5; k++) {
        const int off = 8 + kPoseA * k;
        float tmp[kPoseA];
        pose_lerp_a(a + off, b + off, t, tmp);
        std::memcpy(out + off, tmp, sizeof tmp);
    }
    for (int i = 93; i < kPoseB; i++) out[i] = lerp(a, b, t, i);
}

void pose_lerp_c(const float* a, const float* b, float t, float* out) noexcept {
    out[0] = lerp(a, b, t, 0);
    out[1] = lerp(a, b, t, 1);
    for (int i = 3; i < 8; i++) out[i] = lerp(a, b, t, i);
    lerp4(a, b, t, out, 8);
    lerp4(a, b, t, out, 12);
    lerp4(a, b, t, out, 16);
}

float* transform_aplica_a(const float* tf, float* out, const float* in) noexcept {
    const Pos p = rot_move(tf, in + 4);
    out[4] = p.x;
    out[5] = p.y;
    out[6] = p.z;
    compoe_quat(tf, out, in);  // relê tf e in depois das escritas acima
    return out;
}

float* transform_aplica_b(const float* tf, float* out, const float* in) noexcept {
    const float s = tf[7];
    const float py = s * in[5], px = s * in[4], pz = s * in[6];
    const Rot r(tf, px, py, pz);
    const float ox = ((r.t2 * r.y - r.t1 * r.z) + r.x * r.d) + (r.t0 * r.w + tf[4]);
    const float oy = ((r.t0 * r.z - r.t2 * r.x) + r.y * r.d) + (r.t1 * r.w + tf[5]);
    const float oz = ((r.t1 * r.x - r.t0 * r.y) + r.z * r.d) + (r.t2 * r.w + tf[6]);
    out[4] = ox;
    out[5] = oy;
    out[6] = oz;
    compoe_quat(tf, out, in);
    return out;
}

float* transform_aplica_ponto(const float* tf, float* out, const float* in) noexcept {
    const Pos p = rot_move(tf, in);
    out[0] = p.x;
    out[1] = p.y;
    out[2] = p.z;
    return out;
}

void transform_interpola_sem_escala(const float* a, const float* b, float t,
                                    float* out) noexcept {
    // 0x14018b8f0: sinal de a pelo produto escalar, depois nlerp
    float tmp[4];
    quat_dot_sinal(a, b, tmp);
    quat_nlerp(tmp, b, t, out);

    const float px = lerp(a, b, t, 4), py = lerp(a, b, t, 5), pz = lerp(a, b, t, 6);
    out[4] = px;
    out[5] = py;
    out[6] = pz;
}

}  // namespace d3priv
