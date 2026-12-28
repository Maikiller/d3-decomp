/* 0x1404dcff0 */
typedef unsigned char u8; typedef unsigned u32; typedef __int64 i64; typedef unsigned __int64 u64;
#pragma code_seg(".aux")
struct B{virtual void f(); __forceinline ~B(){}}; struct __declspec(novtable) S:B{ __forceinline ~S(){}};
#pragma code_seg()
void D(void*,u64); void* f(S*p,u32 fl){p->~S(); if(fl&1) D(p,24592); return p;}
