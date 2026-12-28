typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;
u8 sub_1407f0b00(void *u, char *p)
{
    if (p) return (*(u32*)(p+0x18) & 0x101) == 0;
    return 0;
}
