typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;
void sub_14077ac70(int *p, int a, int b, int c, int d)
{
    p[0] = a;
    p[3] = d >> 16;
    p[4] = (u16)d;
    p[1] = b;
    p[2] = c;
}
