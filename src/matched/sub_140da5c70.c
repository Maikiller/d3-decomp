typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
void sub_140da5c70(u8 *o)
{
    u32 n = *(u32 *)o;
    u8 *p = *(u8 **)(o + 8);
    for (; n; n--, p += 0x28) {
        *(u32 *)(p + 0x10) &= ~4;
        *(u32 *)(p + 0x20) = 0xffffffff;
    }
}
