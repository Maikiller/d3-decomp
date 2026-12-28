typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef __int64 s64; typedef unsigned __int64 u64;
#define F(t,p,o) (*(t*)((u8*)(p)+(o)))
#include <string.h>
int sub_140d30b70(u8*c){u8*a,*b;if(c&&(a=F(u8*,c,0))!=0&&(b=F(u8*,a,0x20))!=0){F(s64,c,0x18)=-1;memset(c+0x24,0,8);F(s64,c,0x30)=-1;F(s64,c,0x38)=-1;F(s64,c,0x40)=-1;F(int,c,0x20)=F(int,b,4)>>1;return 0;}return -1;}
