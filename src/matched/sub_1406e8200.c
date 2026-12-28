typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64;
typedef signed char s8; typedef short s16; typedef int s32; typedef long long s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
char sub_1406e8200(u32 *a, char *b){ if(a[0]==F(u32,b,0x18) && a[1]==F(u32,b,0x1c) && a[2]==F(u32,b,0x20)) return 1; return 0; }
