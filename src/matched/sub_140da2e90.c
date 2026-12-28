typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
void sub_140da2e90(u8 *o, u32 v)
{
    u32 n = *(u32 *)(o + 0x10);
    if (n)
        *(u32 *)(*(u8 **)(o + 0x18) + (unsigned __int64)n * 24 - 8) = v;
}
