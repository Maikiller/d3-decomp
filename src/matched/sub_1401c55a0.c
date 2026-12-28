typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64; typedef long long s64;
#define I(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define F(p,o) (*(float*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#include <xmmintrin.h>
typedef struct { u64 a,b; } T;
void sub_1401c55a0(T *a, void *b, int op)
{
 switch(op){ case 1: case 2: _mm_storeu_ps((float*)a,_mm_loadu_ps((float*)b)); break; case 3: *(void**)b=a; break; }
}
