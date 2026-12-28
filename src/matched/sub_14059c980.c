#include <xmmintrin.h>
#include <emmintrin.h>
void sub_140e42990(void*,__m128);
static __forceinline __m128 load3(const float*v){
  __m128 z=_mm_load_ss(v+2);
  __m128 xy=_mm_castpd_ps(_mm_load_sd((const double*)v));
  return _mm_movelh_ps(xy,z);
}
void sub_14059c980(void**p,const float*v){ sub_140e42990(*p,load3(v)); }
