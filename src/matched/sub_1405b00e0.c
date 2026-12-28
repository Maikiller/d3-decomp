/* 0x1405b00e0 */
typedef unsigned char u8; typedef unsigned u32; typedef __int64 i64; typedef unsigned __int64 u64;
struct __declspec(novtable) B{virtual void f(); ~B();}; struct S:B{ ~S();}; S::~S(){}
