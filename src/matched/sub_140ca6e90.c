typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef __int64 s64; typedef unsigned __int64 u64;
#define F(t,p,o) (*(t*)((u8*)(p)+(o)))
int sub_140ca6e90(s8*a,s8*b,int n){int i=0;s8 x,y;do{x=*a++;i++;y=*b++;}while(x&&x==y&&i<n);return x-y;}
