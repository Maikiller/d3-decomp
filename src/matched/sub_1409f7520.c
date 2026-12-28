typedef unsigned long long u64; typedef long long s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { u32 lo, hi; } FT;
FT sub_1409f7520(s64 *p){ FT f; s64 t = ((s64)(int)(*p / 1000000000) + 11644473600LL) * 10000000; f.lo = (u32)t; f.hi = (u32)(t >> 32); return f; }
