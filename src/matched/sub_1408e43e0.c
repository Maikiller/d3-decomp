/* 0x1408e43e0 */
typedef unsigned char u8; typedef unsigned u32; typedef __int64 i64; typedef unsigned __int64 u64;
typedef int(*Fn)(void*); int f(char*p){void*o=*(void**)(p+0x38); int r=(*(Fn**)o)[0x78/8](o); return *(int*)(p+0x2c)==r;}
