typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef __int64 i64;typedef unsigned __int64 u64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
char *sub_140ba0350(char *p){return AT(char*,p,8)+(u64)(AT(u32,p,0x10)-1)*0x1c;}
