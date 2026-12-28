typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define D(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
#pragma code_seg(".aux")
struct Pz { u64 v; __forceinline Pz():v(0) {} ~Pz(); };
struct Pd { u32 v; __forceinline Pd():v(0) {} ~Pd(); };
struct S { Pz a,b,c; Pd d; S(); };
#pragma code_seg()
S::S() {}
