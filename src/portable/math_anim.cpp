// Implementação das funções de matemática de animação. Contrato e proveniência:
// d3priv/math_anim.hpp. Ordem de operações e de escrita idêntica à original.

#include "d3priv/math_anim.hpp"

#include <bit>
#include <cmath>
#include <cstdint>

// Nada de contração em FMA (reforço portável; o build também passa
// /fp:precise e -ffp-contract=off).
#ifdef __clang__
#  pragma STDC FP_CONTRACT OFF
#elif defined(__GNUC__)
#  pragma GCC optimize("fp-contract=off")
#endif

namespace d3priv {
namespace {
inline float troca_sinal(float f) noexcept {
    // XOR do bit de sinal; preserva o conteúdo do NaN (igual ao XORPS 0x80000000).
    std::uint32_t u = std::bit_cast<std::uint32_t>(f);
    u ^= 0x80000000u;
    return std::bit_cast<float>(u);
}
}  // namespace

float quat_dot_sinal(const float* a, const float* b, float* out) noexcept {
    // Produto escalar, na ordem exata da original:
    // ((b.w*a.w) + (a.z*b.z)) + ((a.y*b.y) + (a.x*b.x))
    float w = b[3];  w = w * a[3];
    float yy = a[1]; yy = yy * b[1];
    float zz = a[2]; zz = zz * b[2];
    w = w + zz;
    float xx = a[0]; xx = xx * b[0];
    yy = yy + xx;
    float dot = w + yy;

    // COMISS dot,0 ; JNC caminho-copia  -> copia quando dot >= 0 (ordenado);
    // troca de sinal quando dot < 0 ou NaN. -0.0 >= 0.0 é verdadeiro: não troca.
    if (dot >= 0.0f) {
        out[0] = a[0];
        out[1] = a[1];
        out[2] = a[2];
        out[3] = a[3];
        return dot;
    }
    out[0] = troca_sinal(a[0]);
    out[1] = troca_sinal(a[1]);
    out[2] = troca_sinal(a[2]);
    const float rdot = troca_sinal(dot);
    out[3] = troca_sinal(a[3]);
    return rdot;
}

void quat_nlerp(const float* a, const float* b, float t, float* out) noexcept {
    // lerp de x,y,z: l = (b-a)*t + a (ordem SUBSS/MULSS/ADDSS).
    float lz = b[2]; lz = lz - a[2];
    float ly = b[1]; ly = ly - a[1];
    float lx = b[0]; lx = lx - a[0];
    lz = lz * t;
    ly = ly * t;
    lz = lz + a[2];
    lx = lx * t;
    ly = ly + a[1];
    lx = lx + a[0];
    // Escrita antecipada de out[0..2] ANTES de ler a[3]/b[3] (fidelidade de alias).
    out[2] = lz;
    out[1] = ly;
    out[0] = lx;
    // w depois.
    float lw = b[3]; lw = lw - a[3]; lw = lw * t; lw = lw + a[3];
    // magnitude: (w²+z²)+(x²+y²)
    float z2 = lz * lz;
    float x2 = lx * lx;
    float w2 = lw * lw;
    w2 = w2 + z2;
    float y2 = ly * ly;
    x2 = x2 + y2;
    w2 = w2 + x2;  // soma total
    const float len = std::sqrt(w2);
    const float inv = 1.0f / len;  // 1/sqrt, SEM proteção de zero (igual à original)
    lx = lx * inv;
    ly = ly * inv;
    lz = lz * inv;
    lw = lw * inv;
    out[0] = lx;
    out[1] = ly;
    out[2] = lz;
    out[3] = lw;
}

void matriz_para_quaternion(float* out, const float* m) noexcept {
    const float one = 1.0f;
    const float d0 = m[0], d4 = m[4], d8 = m[8];
    const float s = (d0 + d4) + (d8 + one);  // traço + 1

    float q0, q1, q2, q3;
    if (s >= one) {
        // Ramo do traço (w maior).
        out[3] = s;             q3 = s;
        q0 = m[5] - m[7];       out[0] = q0;
        q1 = m[6] - m[2];       out[1] = q1;
        q2 = m[1] - m[3];       out[2] = q2;
    } else if (d0 >= d4 && d0 >= d8) {
        // m0 maior.
        q0 = ((d0 - d4) - d8) + one;  out[0] = q0;
        q1 = m[3] + m[1];             out[1] = q1;
        q2 = m[6] + m[2];             out[2] = q2;
        q3 = m[5] - m[7];             out[3] = q3;
    } else if (d4 >= d0 && d4 >= d8) {
        // m4 maior.
        q1 = ((d4 - d8) - d0) + one;  out[1] = q1;
        q2 = m[7] + m[5];             out[2] = q2;
        q0 = m[3] + m[1];             out[0] = q0;
        q3 = m[6] - m[2];             out[3] = q3;
    } else {
        // m8 maior (padrão).
        q2 = ((d8 - d0) - d4) + one;  out[2] = q2;
        q0 = m[6] + m[2];             out[0] = q0;
        q1 = m[7] + m[5];             out[1] = q1;
        q3 = m[1] - m[3];             out[3] = q3;
    }

    // Normaliza: soma (q3²+q2²)+(q0²+q1²), 1/sqrt, multiplica; grava 1,2,0,3.
    const float a0 = q0 * q0;
    const float a1 = q1 * q1;
    const float a2 = q2 * q2;
    const float a3 = q3 * q3;
    const float sum = (a3 + a2) + (a0 + a1);
    const float len = std::sqrt(sum);
    const float inv = one / len;
    out[1] = q1 * inv;
    out[2] = q2 * inv;
    out[0] = q0 * inv;
    out[3] = q3 * inv;
}

}  // namespace d3priv
