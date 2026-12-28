typedef unsigned long long u64; typedef long long s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
u8 *sub_140a60300(u8 *f, u8 *l, u8 *d, u8 (*fn)(u8)){ for (; f != l; ++f, ++d) *d = fn(*f); return d; }
