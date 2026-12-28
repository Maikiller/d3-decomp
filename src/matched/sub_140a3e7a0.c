typedef unsigned long long u64; typedef long long s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
int sub_140a3e7a0(const u8 *c){ int n = 0; do { n++; c += ((u64)c[1] << 8) | c[2]; } while (*c == 0x77); return n; }
