typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;
char* sub_14077a320(char *p, u16 h)
{
    u32 s = *(u32*)(p+0x168);
    u32 i = h;
    return (*(char***)(p+0x120))[(u64)i >> (u8)s] + (u64)(i & ((1 << s) - 1)) * 0x12e8;
}
