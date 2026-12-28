/* 0x1403a0cb0 */
typedef unsigned char u8; typedef unsigned u32; typedef __int64 i64; typedef unsigned __int64 u64;
#pragma code_seg(".aux")
struct __declspec(novtable) B{virtual void f(); __forceinline B(){} ~B();};
#pragma code_seg()
struct S:B{u64 a,b,c,d; S();}; S::S():a(0),b(0),c(0),d(0){}
