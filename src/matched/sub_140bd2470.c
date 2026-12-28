typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef __int64 i64;typedef unsigned __int64 u64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
char sub_140bd2470(char *t){return AT(u32,t,0xa0)<AT(u32,t,0x1c);}
