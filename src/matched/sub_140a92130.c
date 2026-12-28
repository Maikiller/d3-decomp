typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define D(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
#define F(p,o) (*(float*)((char*)(p)+(o)))
#pragma code_seg(".aux")
struct Li { u64 a; void *b,*c; u64 d; __forceinline Li():a(0),b(this),c(this),d(0) {} ~Li(); };
struct L { Li i; __forceinline L() {} ~L(); };
struct S { u64 v; L l; S(u64 x); };
#pragma code_seg()
S::S(u64 x) : v(x) {}  /* sub_140a92130 */
