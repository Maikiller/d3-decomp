typedef unsigned long long u64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
u64 *sub_1409f20b0(u64 *first, u64 *last, u64 *dest) { for (; first != last; ++first, ++dest) { *dest = *first; *first = 0; } return dest; }
