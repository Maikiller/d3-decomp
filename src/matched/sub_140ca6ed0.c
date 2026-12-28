typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef __int64 s64; typedef unsigned __int64 u64;
#define F(t,p,o) (*(t*)((u8*)(p)+(o)))
#pragma code_seg(".aux")
static __inline char lc(char c){if(c>='A'&&c<='Z')c+=0x20;return c;}
#pragma code_seg()
int sub_140ca6ed0(char*a,char*b,int n){int i=0;char x,y;do{x=lc(*a++);y=lc(*b++);i++;}while(x&&x==y&&i<n);return x-y;}
