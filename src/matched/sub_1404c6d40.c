typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned __int64 u64;
typedef __int64 s64;
void sub_1404c6d40(u8 *d, u8 *s)
{
    *(int *)(d + 0x9c) = *(int *)(s + 0x0);
    *(int *)(d + 0xa0) = *(int *)(s + 0x4);
    *(int *)(d + 0xa4) = *(int *)(s + 0x8);
    *(int *)(d + 0xa8) = *(int *)(s + 0xc);
    *(int *)(d + 0xac) = *(int *)(s + 0x10);
    *(int *)(d + 0xb0) = *(int *)(s + 0x14);
    *(int *)(d + 0xb4) = *(int *)(s + 0x18);
    *(int *)(d + 0xb8) = *(int *)(s + 0x1c);
    *(int *)(d + 0xbc) = *(int *)(s + 0x20);
    *(int *)(d + 0xc0) = *(int *)(s + 0x24);
    *(int *)(d + 0xc4) = *(int *)(s + 0x28);
}
