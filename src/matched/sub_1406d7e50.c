typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64;
typedef signed char s8; typedef short s16; typedef int s32; typedef long long s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
typedef void (*fn)(void*,u32,u32,void*); void sub_1406d7e50(u64 *o, void *b, u32 *c, u32 *d, void *e){ ((fn)o[0])(b,*c,*d,e); }
