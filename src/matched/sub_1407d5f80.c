typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;
char sub_1407d5f80(char *p, u64 n)
{
    if (n + *(u64*)(p+0x60) >= *(u64*)(p+0x68)) return *(u64*)(p+0x30) == 0;
    return 1;
}
