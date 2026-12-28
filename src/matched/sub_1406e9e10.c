typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64;
typedef signed char s8; typedef short s16; typedef int s32; typedef long long s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
char sub_1406e9e10(int *p){ if(p[0]==0 && p[3]==0 && p[1]==0 && p[2]==0) return 1; return 0; }
