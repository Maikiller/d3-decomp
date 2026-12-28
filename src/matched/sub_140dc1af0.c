typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
int sub_140dc1af0(u32 x)
{
    int n = 0;
    for (; x; x >>= 1)
        n++;
    return n;
}
