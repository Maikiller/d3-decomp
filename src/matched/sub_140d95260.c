typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
u32 sub_140d95260(u8 **pp, u8 n)
{
    u8 *p = *pp;
    u32 v = 0;
    for (; n; n--)
        v = (v << 8) | *p++;
    *pp = p;
    return v;
}
