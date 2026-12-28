/* 0x140b19310 */
typedef unsigned char u8; typedef unsigned u32; typedef __int64 i64; typedef unsigned __int64 u64;
#pragma code_seg(".aux")
struct A{~A();}; struct B{virtual void f(); __forceinline B(){} __forceinline ~B(){}};
#pragma code_seg()
struct S:B{void* p; A a; S(void*q);}; S::S(void*q):p(q){}
