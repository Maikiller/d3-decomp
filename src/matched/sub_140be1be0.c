typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef __int64 i64;typedef unsigned __int64 u64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
typedef struct{u64 a,b;}V;
u64 sub_140be1be0(char *t,u32 *a,V *b){*a=AT(u32,t,0x10);*b=AT(V,t,0);return AT(u64,t,0x18);}
