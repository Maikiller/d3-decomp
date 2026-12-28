typedef unsigned __int64 u64; typedef unsigned int u32; typedef unsigned char u8;
#include <xmmintrin.h>
typedef struct { u8 d[16]; u8 f; } E;
u8 sub_1408c82e0(E*a,int i,float*o){ if(!a[i].f) return 0; { _mm_storeu_ps(o,_mm_loadu_ps((float*)a[i].d)); return 1; } }
