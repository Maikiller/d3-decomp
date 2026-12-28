#include <xmmintrin.h>
__m128 sub_140e42730(void*);
__m128 sub_140e426c0(void*);
typedef struct { float x,y,z,w; } V4;
typedef struct { V4 q; float x,y,z; } Out;
void sub_14059c8a0(void**p,Out*o){
  __m128 q=sub_140e42730(*p);
  __m128 t=sub_140e426c0(*p);
  o->q.y=_mm_cvtss_f32(_mm_shuffle_ps(q,q,0x55));
  o->q.x=_mm_cvtss_f32(q);
  o->q.w=_mm_cvtss_f32(_mm_shuffle_ps(q,q,0xff));
  o->q.z=_mm_cvtss_f32(_mm_shuffle_ps(q,q,0xaa));
  o->x=_mm_cvtss_f32(t);
  o->y=_mm_cvtss_f32(_mm_shuffle_ps(t,t,0x55));
  o->z=_mm_cvtss_f32(_mm_shuffle_ps(t,t,0xaa));
}
