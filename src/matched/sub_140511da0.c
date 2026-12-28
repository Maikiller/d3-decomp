typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned __int64 u64;
typedef __int64 s64;
void sub_140511da0(u8 *p, int a, int b, int c)
{
    *(int *)(p + 0xa84) = a;
    *(int *)(p + 0xa88) = b;
    *(int *)(p + 0xa8c) = c;
}
