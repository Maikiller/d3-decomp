typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned __int64 u64;
typedef __int64 s64;
u8 *sub_1404cb100(u8 *p, u16 i)
{
    return *(u8 **)(p + 0x298) + (u64)i * 0x54;
}
