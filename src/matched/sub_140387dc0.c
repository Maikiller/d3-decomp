/* 0x140387dc0 */
typedef unsigned char u8; typedef unsigned u32; typedef __int64 i64; typedef unsigned __int64 u64;
typedef void(*Fn)(void*); void f(char*p){void*o=*(void**)(p+0x4c8); (*(Fn**)o)[0x208/8](o);}
