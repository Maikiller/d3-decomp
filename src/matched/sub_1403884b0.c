/* 0x1403884b0 */
typedef unsigned char u8; typedef unsigned u32; typedef __int64 i64; typedef unsigned __int64 u64;
typedef void(*Fn)(void*,int,int); void f(char*p,int b){void*o=*(void**)(p+0x4c8); (*(Fn**)o)[0x1c8/8](o,0x1c,b);}
