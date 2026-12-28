typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;
u32 sub_1407cf350(u32 *p)
{
    u32 k = (p[0] << 16) | p[1];
    u32 h = 0x811c9dc5;
    h = (h ^ (u8)k) * 0x1000193;
    h = (h ^ (u8)(k >> 8)) * 0x1000193;
    h = (h ^ (u8)(k >> 16)) * 0x1000193;
    h = (h ^ (k >> 24)) * 0x1000193;
    return h;
}
