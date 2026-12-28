typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;
void sub_1407774b0(char *p, int v)
{
    char *q = *(char**)(p+0x290);
    if (q) *(int*)(q+0xc8) = v;
}
