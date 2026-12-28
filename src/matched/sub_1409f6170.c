typedef unsigned long long u64; typedef long long s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
void sub_1409f6170(u8 *s){ if (s[0x24] & 8) { *(u16*)(s+0xc) = *(u16*)s; *(u16*)(s+0xe) = *(u16*)(s+2); *(u32*)s = 0; } *(u32*)(s+0x24) = 0; }
