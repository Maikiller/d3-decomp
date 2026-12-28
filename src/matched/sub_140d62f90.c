typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef __int64 s64; typedef unsigned __int64 u64;
#define F(t,p,o) (*(t*)((u8*)(p)+(o)))
u64 sub_140d62f90(u8**c){u8*p=*c;return (u64)p[6]|((u64)p[7]<<8)|((u64)p[8]<<16)|((u64)p[9]<<24)|((u64)p[10]<<32)|((u64)p[11]<<40)|((u64)p[12]<<48)|((u64)p[13]<<56);}
