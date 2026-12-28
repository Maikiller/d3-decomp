typedef unsigned long long u64; typedef long long s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
void sub_140a0c610(u8 *p, u32 n, u8 *b){ u32 v = (p[2] << 8) | p[3]; u32 x = n - v; x -= *(u32*)(b+0x30); p[4] = (u8)((int)x >> 8); p[5] = (u8)x; }
