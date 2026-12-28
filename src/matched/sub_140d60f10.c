typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef __int64 s64; typedef unsigned __int64 u64;
#define F(t,p,o) (*(t*)((u8*)(p)+(o)))
void sub_140d60f10(u64*s,u64 d,int e){*(u64*)s=0;((int*)s)[7]=0;s[2]=d;s[1]=s[2];((int*)s)[6]=e;}
