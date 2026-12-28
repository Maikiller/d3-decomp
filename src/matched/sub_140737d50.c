typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64;
typedef signed char s8; typedef short s16; typedef int s32; typedef long long s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
int _fltused; void sub_140737d50(char *p, float v){ F(float,p,0x24)= v>0.0f?v:0.0f; }
