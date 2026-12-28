typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;
int* sub_140834ec0(int *p)
{
    *((u8*)p+4) = 1;
    p[0] = 0;
    p[2] = 0;
    return p;
}
