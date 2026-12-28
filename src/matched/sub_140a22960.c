typedef unsigned long long u64; typedef long long s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
const u8 *sub_140a22960(const u8 *c){ do c += ((u64)c[1] << 8) | c[2]; while (*c == 0x77); return c + 3; }
