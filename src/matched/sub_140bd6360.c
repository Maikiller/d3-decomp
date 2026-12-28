typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef __int64 i64;typedef unsigned __int64 u64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
char *sub_140bd6360(char *p, u32 i){return AT(char*,p,8)+(u64)i*0x1f0;}
