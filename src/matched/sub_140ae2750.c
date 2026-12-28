// flags: /O2 /TP /GS-
#include <xmmintrin.h>
struct K{ void* a; __m128 b; }; struct P{ void* a; float x[4]; }; extern "C" void g(void*,void*);
#pragma pack(1)
struct Q{ void* a; float x[4]; };
extern "C" void sub_140ae2750(void* c,void** a,Q* b){ Q q; q.a=*a; *(__m128*)q.x=_mm_loadu_ps((float*)b); g(c,&q); }
