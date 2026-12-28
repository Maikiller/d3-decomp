typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;
int sub_140776080(char *p)
{
    char *q = *(char**)(p+0x290);
    if (q) return *(int*)(q+0xc8);
    return -1;
}
