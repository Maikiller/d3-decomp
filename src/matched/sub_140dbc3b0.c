typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
#include <string.h>
#pragma intrinsic(memset)
void sub_140dbc3b0(u8 *p)
{
    memset(p, 0, 64);
    *(u16 *)p = 0x203;
    p[2] = 1;
    *(u32 *)(p + 0x3c) = 6;
}
