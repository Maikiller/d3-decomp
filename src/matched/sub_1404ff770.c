typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned __int64 u64;
typedef __int64 s64;
#include <string.h>
void sub_1404ff770(u8 *p) { *(int *)(p + 0xaa0) = 0x78; memset(p + 0xab0, 0, 4); *(int *)(p + 0xaa4) = 0x78; *(u64 *)(p + 0xaa8) = 0x3f800000; }
