typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64;
typedef signed char s8; typedef short s16; typedef int s32; typedef long long s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
void sub_1406e86e0(u32 *s, u32 *d){ u32 v; v=s[0]; d[4]|=1; d[6]=v; v=s[1]; d[4]|=2; d[7]=v; v=s[2]; d[4]|=4; d[8]=v; }
