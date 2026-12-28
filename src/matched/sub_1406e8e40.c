typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64;
typedef signed char s8; typedef short s16; typedef int s32; typedef long long s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
int sub_1406e8e40(int a, int b, int c, int d, int e){ if(a) return 0; if(d==6) return 9; if(d!=1) return -1; if(b){ if(c) return (e==3000)+7; return (e==3000)+5; } if(c) return (e==3000)+3; return (e==3000)+1; }
