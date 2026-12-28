typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;
int sub_140837b80(char *p)
{
    u32 a = *(u32*)(p+0x2d8);
    if (a & 8) return 0;
    if (a & 0x80) return 6;
    a = *(u32*)(p+0x2cc);
    if (a & 0x800) return 0x10;
    if (a & 0x400) return 2;
    if (a & 2) return 0xc;
    return (a & 4) ? 3 : 4;
}
