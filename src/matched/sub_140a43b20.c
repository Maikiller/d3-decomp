typedef unsigned long long u64; typedef long long s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
int sub_140a43b20(const void *pa, const void *pb, u64 n){ u64 d = 0; const u64 *a = (const u64*)pa, *b = (const u64*)pb; const u8 *c, *e;
 for (; n >= 8; n -= 8) d |= *a++ - *b++; c = (const u8*)a; e = (const u8*)b;
 for (; n; --n) d |= (u64)*c++ - (u64)*e++; return (int)((d >> 63) | ((0 - d) >> 63)); }
