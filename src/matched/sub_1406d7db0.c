typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64;
typedef signed char s8; typedef short s16; typedef int s32; typedef long long s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
typedef struct{u32 a,b,c;}V; void *sub_1406d7db0(char *o, u64 *d, V *v){ F(u64,o,0)=*d; F(u32,o,0xc)=v->a; F(u32,o,0x10)=v->b; F(u32,o,0x14)=v->c; return o; }
