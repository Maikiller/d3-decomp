typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned __int64 u64;
typedef __int64 s64;
int sub_1404d4b80(u8 *p) { int r = 0; if (p[0xc] & 4) r = *(int *)(p + 0x14) != 0; return r; }
