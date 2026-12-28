typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64;
typedef signed char s8; typedef short s16; typedef int s32; typedef long long s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
#include <xmmintrin.h>
void *sub_1406d9ed0(char *o, u64 *d, u64 *c, float *v){ F(u64,o,0)=*d; _mm_storeu_ps((float*)(o+0xc), _mm_loadu_ps(v)); F(u64,o,0x20)=*c; return o; }
