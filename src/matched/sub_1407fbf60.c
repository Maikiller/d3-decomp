typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;
u8 sub_1407fbf60(char *p)
{
    return (*(u32*)(p+0x10) & 63) == 63;
}
