typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64;
u64 sub_140180cb0(u64 v)
{
    u64 x;
    v |= v >> 1;
    v |= v >> 2;
    v |= v >> 4;
    v |= v >> 8;
    v |= v >> 16;
    x = v | (v >> 32);
    x = x - ((x >> 1) & 0x5555555555555555ui64);
    x = (x & 0x3333333333333333ui64) + ((x >> 2) & 0x3333333333333333ui64);
    x = (x + (x >> 4)) & 0x0f0f0f0f0f0f0f0fui64;
    x = x + (x >> 8);
    x = x + (x >> 16);
    x = x + (x >> 32);
    return (x & 0x7f) - 1;
}
