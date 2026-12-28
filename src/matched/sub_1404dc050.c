typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned __int64 u64;
typedef __int64 s64;
void sub_1404dc050(u8 *p, u8 *d, int *a, int *b)
{
    *(int *)(d) = *(int *)(p + 0x14);
    *(int *)(d + 4) = *(int *)(p + 0x18);
    *(int *)(d + 8) = *(int *)(p + 0x1c);
    *a = *(int *)(p + 8);
    *b = *(int *)p;
}
