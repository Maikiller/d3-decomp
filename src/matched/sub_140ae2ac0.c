// flags: /O2 /TP /GS-
#include <xmmintrin.h>
struct Q{ __m128 a; __m128 b; }; extern "C" void g(void*,Q*);
extern "C" void sub_140ae2ac0(void* c,float* a,float* b){ Q q; __m128 x=_mm_loadu_ps(a); __m128 y=_mm_loadu_ps(b); _mm_storeu_ps((float*)&q.a,x); _mm_storeu_ps((float*)&q.b,y); g(c,&q); }
