typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define D(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
#define F(p,o) (*(float*)((char*)(p)+(o)))
#pragma code_seg(".aux")
struct Str { char *p; u64 size; u64 cap; char buf[16]; __forceinline Str() { size = 0; p = buf; cap = 0x800000000000000fULL; buf[0] = 0; } ~Str(); };
struct S { int a; u64 b; int c; Str s; S(int x,u64 y,int z); };
#pragma code_seg()
S::S(int x,u64 y,int z) : a(x), b(y), c(z), s() {}  /* sub_140ad10f0 */
