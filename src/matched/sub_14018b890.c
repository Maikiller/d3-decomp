#include <xmmintrin.h>
__m128 __vectorcall sc(float);
extern float A, B, C;
void f(float* out, float* a){
  __m128 r = sc(*a * 0.5f);
  __m128 x = _mm_mul_ss(r, _mm_set_ss(A));
  __m128 y = _mm_mul_ss(r, _mm_set_ss(B));
  __m128 z = _mm_mul_ss(r, _mm_set_ss(C));
  __m128 w = _mm_shuffle_ps(r, r, 1);
  _mm_store_ss(out, x);
  _mm_store_ss(out+1, y);
  _mm_store_ss(out+2, z);
  _mm_store_ss(out+3, w);
}
