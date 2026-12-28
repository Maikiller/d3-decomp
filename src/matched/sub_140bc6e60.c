typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef __int64 i64;typedef unsigned __int64 u64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
void sub_140bc6e60(u8 *p,u32 k){p[0]^=(u8)k;p[1]^=(u8)(k>>8);p[2]^=(u8)(k>>16);p[3]^=(u8)(k>>24);}
