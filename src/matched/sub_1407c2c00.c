typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;
void sub_1407c2c00(char *p)
{
    *(u64*)(p+0x14) = 0;
    *(u16*)(p+0x2c) = 0;
    *(int*)(p+0x1c) = 0;
    *(u64*)(p+0x20) = 0;
    *(int*)(p+0x28) = 0;
    *(u8*)(p+0x2e) = 0;
    *(u64*)(p+0x48) = 0;
    *(u64*)(p+0x68) = 0;
    *(u64*)(p+0x70) = 0;
    *(int*)(p+0x78) = 0;
    *(int*)(p+0x10) = 0;
}
