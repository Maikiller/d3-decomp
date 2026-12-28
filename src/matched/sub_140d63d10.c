typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef __int64 s64; typedef unsigned __int64 u64;
#define F(t,p,o) (*(t*)((u8*)(p)+(o)))
#include <string.h>
typedef struct{u64 q[17];}S;
void sub_140d63d10(void*a,u64 d,u8*s){memset(s,0,0x88);F(u64,s,0x50)=d;}
