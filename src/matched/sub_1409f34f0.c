typedef unsigned long long u64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
u64 sub_1409f34f0(u8 *p, u64 pos) { u64 r = (u32)(*(u32*)(p+0x64) + *(u32*)(p+0x60)); u64 n; if (pos <= r) return 0; pos -= r; n = *(u32*)(p+0x68); return n < pos ? n : pos; }
