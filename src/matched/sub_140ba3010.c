typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef __int64 i64;typedef unsigned __int64 u64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
#include <string.h>
typedef struct{u32 a[4];}V;
void sub_140ba3010(char *d,char *s){memset(d,0,0x40);AT(V,d,0x14)=AT(V,s,0x1c);AT(u32,d,0x10)=AT(u32,s,0x2c);AT(u32,d,0x24)=AT(u32,s,0x30);AT(u64,d,0x28)=AT(u64,s,0x38);AT(u8,d,0x30)=AT(u8,s,0x44);}
