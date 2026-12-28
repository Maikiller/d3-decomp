typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef __int64 i64;typedef unsigned __int64 u64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
u8 sub_140bc9ee0(u32 n){u8 r=1;if(n>0x1000000)r=4;else if(n>0x10000)r=3;else if(n>0x100)r=2;return r;}
