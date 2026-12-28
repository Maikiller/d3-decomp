typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define D(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
#define F(p,o) (*(float*)((char*)(p)+(o)))
#pragma code_seg(".aux")
struct Str0 { char *p; u64 size; struct C { u64 cap:63, top:1; } c; char buf[16]; __forceinline Str0() { size = 0; p = buf; c.cap = 15; c.top = 1; buf[0] = 0; } ~Str0(); };
struct S { Str0 s; u64 x; int y; S(); };
#pragma code_seg()
S::S() : s(), x(0), y(0) {}  /* sub_1409243b0 */
