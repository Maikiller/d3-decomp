typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64;
typedef signed char s8; typedef short s16; typedef int s32; typedef long long s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
void sub_1406f6500(void *a, u32 *d, u32 *s, void *x, char *o){ if(!F(u32,o,0x60)) *d=*s; }
