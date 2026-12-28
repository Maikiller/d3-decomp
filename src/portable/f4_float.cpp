// F4 frente FLOAT (equipe). Reimplementacoes portaveis de funcoes TIER A float
// do exe D3_280_x64. Usa intrinsics SSE (<immintrin.h>): cada op mapeia 1:1 na
// instrucao original (divss/sqrtss/maxss/cvttss2si/...), garantindo resultado
// IEEE bit-identico sem reordenacao do compilador. Nao e asm e nao chama a
// original: e C++ portavel para qualquer x86-64. Verificado por tools/f4_runner
// (difs=0, 3 sementes). Ordem das operacoes = ordem do disassembly (critico p/ fp).
#include <immintrin.h>

#include "d3priv/f4.hpp"

namespace d3priv {
namespace {

// 0x1401c47f0 : int(float) — piso-para-inteiro.
//   i = (int)trunc(x); se x<0 (ou NaN), i-- .  [cvttss2si + comiss/jae/dec]
int floor_to_int(float x) {
    int i = _mm_cvtt_ss2si(_mm_set_ss(x));
    if (!(x >= 0.0f)) i -= 1;
    return i;
}

// 0x1403d0d70 : float(float x, float y) — resto positivo (x - trunc(x/y)*y, +y se <0).
float fmod_pos(float x, float y) {
    __m128 X = _mm_set_ss(x), Y = _mm_set_ss(y);
    int t = _mm_cvtt_ss2si(_mm_div_ss(X, Y));
    __m128 tf = _mm_cvt_si2ss(_mm_setzero_ps(), t);
    __m128 r = _mm_sub_ss(X, _mm_mul_ss(tf, Y));
    if (!(_mm_cvtss_f32(r) >= 0.0f)) r = _mm_add_ss(r, Y);
    return _mm_cvtss_f32(r);
}

// 0x1404d2b60 : float(a,b,c,d,e) — raiz (maxima) de e*x^2 + d*x + (c - b/a) = 0.
//   e~0 (|e|<1e-6, via comiss/jae): ramo linear (b/a - c)/d.
//   senao: disc = d*d - 4*e*(c-b/a); disc<=0 (ou NaN) -> 0; senao max das 2 raizes.
float quad_max_root(float a, float b, float c, float d, float e) {
    __m128 A = _mm_set_ss(a), B = _mm_set_ss(b), C = _mm_set_ss(c), D = _mm_set_ss(d),
           E = _mm_set_ss(e);
    __m128 ba = _mm_div_ss(B, A);
    if (!(e >= 1e-6f)) {  // comiss e,eps ; jae (toma se e>=eps) -> senao linear
        return _mm_cvtss_f32(_mm_div_ss(_mm_sub_ss(ba, C), D));
    }
    __m128 cmba = _mm_sub_ss(C, ba);
    __m128 e4 = _mm_mul_ss(E, _mm_set_ss(4.0f));
    __m128 dd = _mm_mul_ss(D, D);
    __m128 disc = _mm_sub_ss(dd, _mm_mul_ss(cmba, e4));
    if (!(_mm_cvtss_f32(disc) > 0.0f)) return 0.0f;  // comiss disc,0 ; jbe -> 0
    __m128 s = _mm_sqrt_ss(disc);
    __m128 he = _mm_div_ss(_mm_set_ss(0.5f), E);
    __m128 r1 = _mm_mul_ss(_mm_sub_ss(s, D), he);               // (+sqrt - d)*(0.5/e)
    __m128 neg = _mm_xor_ps(s, _mm_set_ss(-0.0f));              // -sqrt
    __m128 r2 = _mm_mul_ss(_mm_sub_ss(neg, D), he);            // (-sqrt - d)*(0.5/e)
    return _mm_cvtss_f32(_mm_max_ss(r2, r1));  // maxss xmm0=r2, xmm2=r1 (src p/ NaN)
}

// 0x14018acb0 : float(a1..a9) — produto triplo / determinante 3x3.
//   a1*a5*a9 - a1*a6*a8 + a2*a6*a7 - a2*a4*a9 + a3*a4*a8 - a3*a5*a7
//   (ordem de acumulacao fiel ao disassembly)
float det3(float a1, float a2, float a3, float a4, float a5, float a6, float a7, float a8,
           float a9) {
    __m128 A1 = _mm_set_ss(a1), A2 = _mm_set_ss(a2), A3 = _mm_set_ss(a3), A4 = _mm_set_ss(a4),
           A5 = _mm_set_ss(a5), A6 = _mm_set_ss(a6), A7 = _mm_set_ss(a7), A8 = _mm_set_ss(a8),
           A9 = _mm_set_ss(a9);
    __m128 t8 = _mm_mul_ss(A1, A5);
    __m128 t0 = _mm_mul_ss(A1, A6);
    __m128 t9 = _mm_mul_ss(A3, A5);
    t8 = _mm_mul_ss(t8, A9);           // a1*a5*a9
    t0 = _mm_mul_ss(t0, A8);           // a1*a6*a8
    t8 = _mm_sub_ss(t8, t0);
    __m128 u0 = _mm_mul_ss(A2, A6);
    __m128 u1 = _mm_mul_ss(A2, A4);
    u1 = _mm_mul_ss(u1, A9);           // a2*a4*a9
    u0 = _mm_mul_ss(u0, A7);           // a2*a6*a7
    t9 = _mm_mul_ss(t9, A7);           // a3*a5*a7
    t8 = _mm_add_ss(t8, u0);
    t8 = _mm_sub_ss(t8, u1);
    __m128 v = _mm_mul_ss(A3, A4);
    v = _mm_mul_ss(v, A8);             // a3*a4*a8
    t8 = _mm_add_ss(t8, v);
    t8 = _mm_sub_ss(t8, t9);
    return _mm_cvtss_f32(t8);
}

}  // namespace

void registrar_f4_float() {
    f4_add(0x1401c47f0ull, "floor_to_int", SIG_I_F, reinterpret_cast<void*>(&floor_to_int));
    f4_add(0x1403d0d70ull, "fmod_pos", SIG_F_FF, reinterpret_cast<void*>(&fmod_pos));
    f4_add(0x1404d2b60ull, "quad_max_root", SIG_F_5F, reinterpret_cast<void*>(&quad_max_root));
    f4_add(0x14018acb0ull, "det3", SIG_F_9F, reinterpret_cast<void*>(&det3));
}

}  // namespace d3priv
