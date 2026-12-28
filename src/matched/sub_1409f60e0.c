typedef unsigned long long u64; typedef long long s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
char *sub_1409f60e0(char *p, char *c, u64 n){ for (; n; ++p) { --n; if (*p == *c) return p; } return 0; }
