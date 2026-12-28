typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
u32 sub_14011f670(u32 c)
{
    u32 r = c & 1;
    if (c & 2) r |= 2;
    if (c & 4) r |= 4;
    if (c & 0x20) r |= 8;
    if (c & 0x100) r |= 0x10;
    if (c & 0x10) r |= 0x40;
    if ((c & 0x90) != 0x10) r |= 0x20;
    return r;
}

