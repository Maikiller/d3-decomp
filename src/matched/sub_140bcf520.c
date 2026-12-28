typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef __int64 i64;typedef unsigned __int64 u64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
char sub_140bcf520(char *t,u64 a,u64 *b,u64 *c,u64 d,u64 e,u64 f,u64 g){if(!a)return 3;AT(u64,t,0x10)=a;AT(u64,t,0x38)=*b;AT(u64,t,0x40)=*c;AT(u64,t,0x48)=d;AT(u64,t,0x50)=e;AT(u64,t,0x58)=f;AT(u64,t,0x60)=g;AT(u32,t,0x34)=6;AT(u8,t,0x69)=1;return 0;}
