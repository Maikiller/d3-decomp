typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef __int64 s64; typedef unsigned __int64 u64;
#define F(t,p,o) (*(t*)((u8*)(p)+(o)))
char*sub_140d1f7d0(char*s){char*p,*d;char c;if(!s)return 0;p=s;d=s;while((c=*p)!=0){*d=c;p+=2;d++;}*d=0;return s;}
