typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned __int64 u64;
typedef __int64 s64;
void sub_1404d4ed0(u8 *p, int a, int b)
{
    *(int *)(p + 4) = a;
    *(int *)(p + 0x38) = 0;
    *(u64 *)(p + 0x30) = 0;
    *(int *)(p + 0x3c) = b;
    *(int *)p = 2;
}
