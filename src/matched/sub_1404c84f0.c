typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned __int64 u64;
typedef __int64 s64;
u8 *sub_1404c84f0(u8 **p, u16 i)
{
    u8 *a = *p;
    return *(u8 **)(a + 0x120) + ((u64)i << 7);
}
