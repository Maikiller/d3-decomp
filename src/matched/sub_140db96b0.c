typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned __int64 u64;
void sub_140db96b0(u8 *o)
{
    *(u32 *)(o + 0x3c) = 9;
    *(u64 *)o = 0;
    *(u64 *)(o + 0x18) = 0;
    o[0x20] = 0;
    *(u64 *)(o + 0x28) = 0;
    *(u32 *)(o + 0x78) = 0;
}
