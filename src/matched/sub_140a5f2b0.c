typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define D(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
#define F(p,o) (*(float*)((char*)(p)+(o)))
#pragma code_seg(".aux")
struct Uz { u64 a,b; __forceinline Uz(Uz &&o):a(o.a),b(o.b) { o.a=0; o.b=0; } ~Uz(); };
struct T { Uz u; u64 c,d; __forceinline T(T &&o):u(static_cast<Uz&&>(o.u)),c(o.c),d(o.d) { o.d=0; } ~T(); };
inline void *operator new(u64,void*p){return p;}

#pragma code_seg()
T *sub_140a5f2b0(T *a,T *e,T *d) { for(;a!=e;++d,++a) new(d) T(static_cast<T&&>(*a)); return d; }  /* sub_140a5f2b0 */
