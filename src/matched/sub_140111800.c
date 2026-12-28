#include <xmmintrin.h>
extern void*V1[],*V2[],*V3[],*V4[];
#pragma code_seg(".aux")
struct A{void*vt; __forceinline A(){vt=V1;} ~A();};
struct M{void*a,*b; __forceinline M(){_mm_storeu_ps((float*)&a,_mm_setzero_ps()); a=V2;} ~M();};
struct B:A{M m; __forceinline B(){vt=V3;}};
#pragma code_seg()
struct S:B{S();};
S::S(){vt=V4;}
