#include <xmmintrin.h>
__m128 F(void*);
struct V{float x,y,z;};
struct S{ void*o; V get(); };
V S::get(){
  __m128 v=F(o);
  V r;
  r.x=v.m128_f32[0]; r.y=_mm_cvtss_f32(_mm_shuffle_ps(v,v,0x55)); r.z=_mm_cvtss_f32(_mm_shuffle_ps(v,v,0xaa));
  return r;
}
