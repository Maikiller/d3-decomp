typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;
u8 sub_1407d5fa0(char *p, u64 n)
{
    return n + *(u64*)(p+0x60) >= *(u64*)(p+0x68);
}
