typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;typedef long long s64;
#include <xmmintrin.h>
typedef struct{float pad[3]; float w; __m128 v;}A; __m128* sub_140e58390(A*a, __m128*out, __m128*m){ __m128 v=a->v; __m128 w=_mm_set1_ps(a->w); __m128 r=_mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(v,v,0x55),m[1]),_mm_mul_ps(_mm_shuffle_ps(v,v,0),m[0])),_mm_mul_ps(_mm_shuffle_ps(v,v,0xaa),m[2])),m[3]); out[0]=_mm_sub_ps(r,w); out[1]=_mm_add_ps(r,w); return out; }
