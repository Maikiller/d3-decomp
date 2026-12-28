typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64;
typedef signed char s8; typedef short s16; typedef int s32; typedef long long s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
char sub_1406e81b0(u32 *a, u32 *b){ if(a[0]==b[0] && a[1]==b[1] && a[2]==b[2] && a[3]==b[3]) return 1; return 0; }
