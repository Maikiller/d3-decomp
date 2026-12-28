/* 0x140393560 */
typedef unsigned char u8; typedef unsigned u32; typedef __int64 i64; typedef unsigned __int64 u64;
typedef int(*Fn)(void*); u64 f(char*p){int i=(*(Fn**)p)[0x330/8](p); return *(u64*)(p+(i64)i*0x30a0+0x3368);}
