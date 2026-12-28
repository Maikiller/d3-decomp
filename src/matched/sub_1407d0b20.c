/* 0x1407d0b20 */
typedef unsigned char u8; typedef unsigned u32; typedef __int64 i64; typedef unsigned __int64 u64;
extern u32 g1; __declspec(dllimport) void*** F(u32); void* f(void){return *(void**)(*(char**)(*(char**)*F(g1)+0x1d0)+0x18);}
