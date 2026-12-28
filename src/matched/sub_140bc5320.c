typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef __int64 i64;typedef unsigned __int64 u64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
u8 *sub_140bc5320(u8 *p,u8 c,u64 n){u8 *e=p+n;while(p<e){if(*p!=c)return p;p++;}return 0;}
