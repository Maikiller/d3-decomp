typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64;
typedef signed char s8; typedef short s16; typedef int s32; typedef long long s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
int sub_140736ff0(char *p){ if(!F(u32,p,0xc0)) return F(int,p,0x11c); return -1; }
