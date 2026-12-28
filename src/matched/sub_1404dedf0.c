typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned __int64 u64;
typedef __int64 s64;
int sub_1404dedf0(u8 *p) { int x = *(int *)(p + 0x28); int v = x == 0x7fffffff ? 0 : x; v++; *(int *)(p + 0x28) = v; return v; }
