typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;
u64 sub_1407d5620(char *p)
{
    u64 e = *(u64*)(p+0x68), b = *(u64*)(p+0x60);
    return e < b ? 0 : e - b;
}
