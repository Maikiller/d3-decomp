typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
#pragma code_seg(".aux")
struct B { u64 a, b; __forceinline B() : a(0), b(0) {} ~B(); };
struct A { B b; int c; u64 d; int e; __forceinline A() : c(0), d(0), e(1) {} ~A(); };
struct S { A x, y; S(); };
#pragma code_seg()
S::S() {}
