typedef unsigned long long u64; typedef long long s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
u32 sub_140a0dc90(u8 c){ if (c > 0x61) return c; if (c >= 0x55) return 0x55; if (c >= 0x48) return 0x48; if (c >= 0x3b) return 0x3b; return c >= 0x2e ? 0x2e : 0x21; }
