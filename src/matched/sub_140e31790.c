/* 0x140e31790 */
typedef unsigned char u8; typedef unsigned u32; typedef __int64 i64; typedef unsigned __int64 u64;
#pragma code_seg(".aux")
struct B{virtual void f(); __forceinline ~B(){}};
#pragma code_seg()
struct __declspec(novtable) S:B{ ~S();}; S::~S(){}
