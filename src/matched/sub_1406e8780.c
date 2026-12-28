typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64;
typedef signed char s8; typedef short s16; typedef int s32; typedef long long s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
typedef struct{u64 a,b;u32 c;}S; typedef struct{char p[0x10]; u32 has; char q[0x20]; u32 c; char r[8]; u64 a,b;}D; static __forceinline void a_(D*d,u64 v){d->has|=0x40;d->a=v;} static __forceinline void b_(D*d,u64 v){d->has|=0x80;d->b=v;} static __forceinline void c_(D*d,u32 v){d->has|=0x20;d->c=v;} void sub_1406e8780(S *s, D *d){ a_(d,s->a); b_(d,s->b); c_(d,s->c); }
