typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef __int64 i64;typedef unsigned __int64 u64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
char sub_140bb3ce0(char *p){u32 n=AT(u32,AT(char*,p,0x10),0x40);if(n)return !((double)AT(u64,p,0x40)/(double)n>=AT(double,AT(char*,p,8),0x530));return 0;}
