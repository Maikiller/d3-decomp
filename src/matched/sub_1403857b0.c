/* 0x1403857b0 */
typedef unsigned char u8; typedef unsigned u32; typedef __int64 i64; typedef unsigned __int64 u64;
typedef void(*Fn)(void*,int); void f(char*p,int i){void*o=*(void**)(p+(i64)i*8+0x518); if(o) (*(Fn**)o)[6](o,2);}
