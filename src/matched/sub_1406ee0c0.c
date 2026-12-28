typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64;
typedef signed char s8; typedef short s16; typedef int s32; typedef long long s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
int sub_1406ee0c0(int x, int y){ switch(x){ case 0: case 100: case 200: case 400: case 3000: return 1; case 300: return 1; case 1000: return y; default: return 0; } }
