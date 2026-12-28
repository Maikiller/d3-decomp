typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned __int64 u64;
typedef __int64 s64;
int sub_1404ef410(u8 *p)
{
    if (*(int *)(p + 0x14) > 0)
        return *(u32 *)(*(u8 **)(*(u8 **)(p + 0x20) + 0x220) + 0x118) & 1;
    return 0;
}
