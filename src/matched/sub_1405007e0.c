typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned __int64 u64;
typedef __int64 s64;
void sub_1405007e0(u8 *p, int a, int b)
{
    *(int *)(p + 0xec0) = a;
    *(int *)(p + 0xedc) = b;
}
