typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64;
typedef struct { u16 m : 10, e : 5, s : 1; } H;
float sub_140189bc0(const u16 *p)
{
    u16 v = *p;
    H h;
    u32 r;
    if (!v)
        return 0.0f;
    h = *(H *)&v;
    r = ((h.e << 23) + 0x38000000) | (h.m << 13) | ((v << 16) & 0x80000000);
    return *(float *)&r;
}
