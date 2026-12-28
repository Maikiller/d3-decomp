typedef unsigned long long u64; typedef long long s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
void sub_140a42bd0(u64 *a, u64 b){ if (a && b) { a[3] = b; a[2] = (a[2] & ~2ULL) | 1; } }
