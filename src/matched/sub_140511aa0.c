typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned __int64 u64;
typedef __int64 s64;
#include <string.h>
void sub_140511aa0(u8 *p) { *(int *)(p + 0xa60) = -1; memset(p + 0xa64, 0, 8); }
