// Phase 3 MOV-A. Contract and provenance: d3priv/mov_a.hpp.

#include "d3priv/mov_a.hpp"

#include "d3priv/math_anim.hpp"

#include <bit>
#include <cmath>
#include <cstring>

#ifdef __clang__
#  pragma STDC FP_CONTRACT OFF
#elif defined(__GNUC__)
#  pragma GCC optimize("fp-contract=off")
#endif

namespace d3priv {
namespace {

constexpr float f32(std::uint32_t u) noexcept { return std::bit_cast<float>(u); }

// .rdata constants (exact bits).
constexpr float kEps = f32(0x358637bd);      // 1e-6   (0x140fcd918)
constexpr float kPi = f32(0x40490fdb);       // 0x140fce508
constexpr float kMeioPi = f32(0x3fc90fdb);   // 0x140fce504
constexpr float k3MeioPi = f32(0x4096cbe4);  // 0x140fce50c
constexpr float kDoisPi = f32(0x40c90fdb);   // 0x140fce510
constexpr float k16Pi = f32(0x42490fdb);     // 0x140fce514

// atan(w) for |w| <= 1: polynomial of 0x140fce4dc..4f8, already multiplied by w.
float atan_poli(float w) noexcept {
    const float w2 = w * w;
    float p = w2 * f32(0x3caaae5f);
    p = p - f32(0x3dae5a36);
    p = p * w2;
    p = p + f32(0x3e3876e2);
    p = p * w2;
    p = p - f32(0x3ea91d04);
    p = p * w2;
    p = p + f32(0x3f7ff738);
    return p * w;
}

// Repeated snippet (inline) in 17d5e0, 18c760 and 4e3f60.
float normaliza_0_2pi(float a) noexcept {
    float r = -k16Pi;
    bool sobe = true;  // NaN and a < -16pi: starts at -16pi
    if (a >= -k16Pi) {
        r = a < k16Pi ? a : k16Pi;  // MINSS
        sobe = !(r >= 0.0f);
    }
    if (sobe) {
        do r = r + kDoisPi;
        while (!(r >= 0.0f));
    }
    if (r > kDoisPi) {
        do r = r + -kDoisPi;
        while (r > kDoisPi);
    }
    return r;
}

}  // namespace

float atan2_0_2pi(float y, float x) noexcept {
    if (!(std::fabs(x) > kEps)) return y > 0.0f ? kMeioPi : k3MeioPi;
    const float z = y / x;
    float r;
    if (z > 1.0f)
        r = kMeioPi - atan_poli(1.0f / z);
    else if (z >= -1.0f)
        r = atan_poli(z);
    else  // z < -1 or NaN
        r = -kMeioPi - atan_poli(1.0f / z);
    if (!(x >= 0.0f)) r = r + -kPi;
    return normaliza_0_2pi(r);
}

float angulo_normaliza_0_2pi(float a) noexcept { return normaliza_0_2pi(a); }

float angulo_diferenca(float de, float para) noexcept {
    float r = normaliza_0_2pi(para - de);
    if (r > kPi) r = r - kDoisPi;
    return r;
}

float aproxima_valor(std::int64_t, float atual, float alvo, float passo) noexcept {
    if (alvo >= atual) {
        const float r = atual + passo;
        return r < alvo ? r : alvo;  // MINSS
    }
    const float r = atual - passo;
    return r > alvo ? r : alvo;  // MAXSS
}

float raiz_quadratica_tempo(float a, float b, float c) noexcept {
    const float menos_b = -b;
    float d = a + a;
    d = d * c;
    d = d + b * b;
    d = d > 0.0f ? d : 0.0f;  // MAXSS: NaN becomes 0
    return (menos_b - std::sqrt(d)) / a;
}

void quat_normaliza(float* q) noexcept {
    const float x = q[0], y = q[1], z = q[2], w = q[3];
    const float soma = (w * w + z * z) + (x * x + y * y);
    const float inv = 1.0f / std::sqrt(soma);
    q[2] = z * inv;
    q[3] = w * inv;
    q[0] = x * inv;
    q[1] = y * inv;
}

float vec2_normaliza(float* v) noexcept {
    const float x = v[0], y = v[1];
    const float len = std::sqrt(x * x + y * y);
    if (!(len > kEps)) return 0.0f;
    const float inv = 1.0f / len;
    v[0] = x * inv;
    v[1] = y * inv;
    return len;
}

void vec3_limita_50(float* v) noexcept {
    float x = v[0], y = v[1], z = v[2];
    const float n2 = (x * x + y * y) + z * z;
    if (!(n2 > 2500.0f)) return;
    const float len = std::sqrt(n2);
    if (len > kEps) {
        const float inv = 1.0f / len;
        x = x * inv;
        y = y * inv;
        z = z * inv;
    }
    v[0] = x * 50.0f;
    v[1] = y * 50.0f;
    v[2] = z * 50.0f;
}

float* vec3_reflete(std::int64_t, float* out, const float* v, const float* n) noexcept {
    const float nx = n[0], ny = n[1], nz = n[2];
    const float mx = -v[0], my = -v[1], mz = -v[2];
    const float d = (ny * my + nx * mx) + nz * mz;
    float x = nx * d - mx;
    float y = ny * d - my;
    float z = nz * d - mz;
    x = x + x;
    y = y + y;
    z = z + z;
    out[0] = x + mx;
    out[1] = y + my;
    out[2] = z + mz;
    return out;
}

void quat_mul(const float* a, float* out, const float* b) noexcept {
    const float ax = a[0], ay = a[1], az = a[2], aw = a[3];
    const float bx = b[0], by = b[1], bz = b[2], bw = b[3];
    const float r0 = ((ay * bz - az * by) + ax * bw) + bx * aw;
    const float r1 = ((bx * az - ax * bz) + bw * ay) + aw * by;
    const float r2 = ((ax * by - bx * ay) + bw * az) + aw * bz;
    const float r3 = ((aw * bw - bx * ax) - by * ay) - az * bz;
    out[0] = r0;
    out[1] = r1;
    out[2] = r2;
    out[3] = r3;
}

float* quat_rotaciona_vec3(const float* q, float* out, const float* v) noexcept {
    const float qx = q[0], qy = q[1], qz = q[2], qw = q[3];
    const float vx = v[0], vy = v[1], vz = v[2];
    const float t0 = (qy * vz - qz * vy) + vx * qw;
    const float t1 = (vx * qz - qx * vz) + qw * vy;
    const float t2 = (qx * vy - vx * qy) + qw * vz;
    const float t3 = (qx * vx + vy * qy) + qz * vz;
    out[0] = ((t2 * qy - t1 * qz) + qx * t3) + t0 * qw;
    out[1] = ((t0 * qz - t2 * qx) + qy * t3) + t1 * qw;
    out[2] = ((t1 * qx - t0 * qy) + qz * t3) + t2 * qw;
    return out;
}

float* quat_velocidade_angular(float* out, const float* q1, const float* q2, float k) noexcept {
    float x = q2[0], y = q2[1], z = q2[2], w = q2[3];
    const float ax = q1[0], ay = q1[1], az = q1[2], aw = q1[3];
    const float dot = (w * aw + z * az) + (y * ay + x * ax);
    if (!(dot >= 0.0f)) {
        w = -w;
        x = -x;
        y = -y;
        z = -z;
    }
    const float k2 = k + k;
    float dw = (w - aw) * k;
    dw = dw + dw;
    const float d[4] = {k2 * (x - ax), k2 * (y - ay), k2 * (z - az), dw};
    const float conj[4] = {-ax, -ay, -az, aw};
    float r[4];
    quat_mul(d, r, conj);
    out[0] = r[0];
    out[2] = r[2];
    out[1] = r[1];
    return out;
}

void quat_interpola_curto(const float* a, const float* b, float t, float* out) noexcept {
    float tmp[4];
    quat_dot_sinal(a, b, tmp);
    quat_nlerp(tmp, b, t, out);
}

int vec3_id_igual(const void* a, const void* b) noexcept {
    const auto* pa = static_cast<const unsigned char*>(a);
    const auto* pb = static_cast<const unsigned char*>(b);
    std::int32_t ia, ib;
    std::memcpy(&ia, pa + 12, 4);
    std::memcpy(&ib, pb + 12, 4);
    if (ia != ib) return 0;
    float va[3], vb[3];
    std::memcpy(va, pa, 12);
    std::memcpy(vb, pb, 12);
    for (int i = 0; i < 3; i++)
        if (vb[i] < va[i] || vb[i] > va[i]) return 0;  // NaN is neither < nor >
    return 1;
}

}  // namespace d3priv
