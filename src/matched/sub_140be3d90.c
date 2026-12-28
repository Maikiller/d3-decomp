typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef __int64 i64;typedef unsigned __int64 u64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
u64 sub_140be3d90(char *t){return (u64)(AT(u32,t,0x10)&0x3fffffff)+0x1e;}
