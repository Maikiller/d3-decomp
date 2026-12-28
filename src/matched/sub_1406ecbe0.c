typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64;
typedef signed char s8; typedef short s16; typedef int s32; typedef long long s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
int sub_1406ecbe0(u32 t, u32 *s){ if(s[5] && t>=s[6]){ u32 e=s[7]; if(t<e) return 1; s[0]=e; s[5]=0; } return 0; }
