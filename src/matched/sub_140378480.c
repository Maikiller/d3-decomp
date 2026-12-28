/* 0x140378480 */
typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
#include <string.h>
typedef struct { u64 a,b,c,d,e; } E;
void sub_140378480(E *f, E *l) { for (; f != l; ++f) memset(f, 0, sizeof(E)); }
