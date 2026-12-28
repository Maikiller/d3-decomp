typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;
void sub_1408384c0(int *d, int v, int *r, int *q)
{
    *r = v % *d;
    *q = v / *d;
}
