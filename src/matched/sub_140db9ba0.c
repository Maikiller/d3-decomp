typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
u32 sub_140db9ba0(u8 **o)
{
    u8 *p = *o;
    return ((((u32)p[0x11] << 8 | p[0x10]) << 8 | p[0xf]) << 8) | p[0xe];
}
