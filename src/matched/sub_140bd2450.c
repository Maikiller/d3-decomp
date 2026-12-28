typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef __int64 i64;typedef unsigned __int64 u64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
u32 *sub_140bd2450(char *t,u32 *o,u8 i){t+=(u64)i*32;o[0]=AT(u32,t,0x18);o[1]=AT(u32,t,0x1c);return o;}
