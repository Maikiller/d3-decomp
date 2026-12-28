typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef __int64 s64; typedef unsigned __int64 u64;
#define F(t,p,o) (*(t*)((u8*)(p)+(o)))
int sub_140d1f740(s16*a,s16*b){s16 x,y;do{x=*a++;y=*b++;}while(x&&x==y);return x-y;}
