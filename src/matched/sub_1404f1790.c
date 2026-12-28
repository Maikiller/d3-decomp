typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned __int64 u64;
typedef __int64 s64;
u8 sub_1404f1790(u8 *o)
{
    u8 *p = *(u8 **)(o + 0x18);
    return p ? p[0x64] : 0;
}
