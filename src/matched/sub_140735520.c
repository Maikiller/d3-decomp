typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64;
typedef signed char s8; typedef short s16; typedef int s32; typedef long long s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
void sub_140735520(u32 *p, u32 a, u32 b, u32 c, u32 d){ p[3]=d; p[0]=a; p[1]=b; p[2]=c; }
