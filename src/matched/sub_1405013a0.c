typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned __int64 u64;
typedef __int64 s64;
void sub_1405013a0(u8 *p)
{
    *(u64 *)(p + 0x9f8) = 1;
    *(u64 *)(p + 0xa00) = 0;
    *(int *)(p + 0xa08) = 0;
}
