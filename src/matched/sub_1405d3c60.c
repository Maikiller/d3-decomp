typedef unsigned int u32;
typedef unsigned char u8;
u32 sub_1405d3c60(const u8 *p)
{
    u32 a = p[3], g = p[1], b = p[2], r = p[0];
    if ((u8)a < 255) {
        u32 x = a * b * 0x10203;
        u32 y = a * r * 0x10203;
        u32 z = a * g * 0x10203;
        u32 v = (x & 0xff0000ff) | (y >> 16);
        u32 w = z >> 24;
        return (v >> 8) | (w << 8);
    }
    g <<= 8;
    b <<= 16;
    return g | b | r;
}
