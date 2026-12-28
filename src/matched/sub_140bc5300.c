typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef __int64 i64;typedef unsigned __int64 u64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
char sub_140bc5300(u8 *b,u64 i){return (b[i>>3]&(0x80>>(i&7)))!=0;}
