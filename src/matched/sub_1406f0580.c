typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64;
typedef signed char s8; typedef short s16; typedef int s32; typedef long long s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
int sub_1406f0580(int x){ switch(x){ case 1: case 2: case 3: case 7: case 8: return 1; default: return 0; } }
