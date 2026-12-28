typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef __int64 s64; typedef unsigned __int64 u64;
#define F(t,p,o) (*(t*)((u8*)(p)+(o)))
int sub_140d2a400(int**c,int d){int*a=*c;if(a[0]!=9)return 0;a[6]=d;return 1;}
