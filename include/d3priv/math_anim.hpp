// Animation math functions of Diablo III 2.8.0 x64, decompiled.
//
// Provenance (confirmed in REA, exe SHA 753d5f79...; final proof = compare
// mode in game, since the differential on Linux only tests g++):
//   quat_dot_sinal        0x14018c1b0  (36? -> 180 B, 2 branches)
//   quat_nlerp            0x14018c0d0  (215 B)
//   matriz_para_quaternion 0x14018ab00 (424 B, Shepperd's method, 4 branches)
//
// Fidelity rules (from the survey):
//   - accumulates/operates in float; does NOT contract into FMA (compile with /fp:precise and
//     -ffp-contract=off) and order of sums identical to the original.
//   - sign flip by bit (XOR 0x80000000), so that NaN contents match.
//   - compares COMISS/JNC: NaN takes the "not greater-or-equal" path; -0.0 == 0.0.
//   - the write order on output is the original's (alias fidelity when the
//     output points to the same location as an input).

#ifndef D3PRIV_MATH_ANIM_HPP
#define D3PRIV_MATH_ANIM_HPP

namespace d3priv {

// 0x14018c1b0. a=rcx, b=rdx (quaternions of 4 floats), out=r8.
// Writes to out quaternion a with the sign flipped on ALL 4 components
// if the dot product(a,b) < 0 or NaN (short path); otherwise copies a. Returns
// the dot product already "positive" (sign flipped in the same case).
float quat_dot_sinal(const float* a, const float* b, float* out) noexcept;

// 0x14018c0d0. a=rcx, b=rdx, t=xmm2, out=r9. quaternion nlerp:
// out = normalize( a + (b-a)*t ) on the 4 components. No protection for
// zero length (direct 1/sqrt). Stores out[0..2] before reading a[3]/b[3].
void quat_nlerp(const float* a, const float* b, float t, float* out) noexcept;

// 0x14018ab00. out=rcx, m=rdx (matrix in the game's layout, offsets 0..0x20).
// Matrix -> normalized quaternion (Shepperd: picks the largest among trace and the
// diagonal m0/m4/m8 for stability, 4 branches). Writes the output in the middle of the
// reads (order preserved).
void matriz_para_quaternion(float* out, const float* m) noexcept;

}  // namespace d3priv

#endif  // D3PRIV_MATH_ANIM_HPP
