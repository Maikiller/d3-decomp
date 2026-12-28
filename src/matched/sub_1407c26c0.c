typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;
void sub_1407c26c0(char *p)
{
    *(volatile u64*)(p+0x10) = 0;
    *(volatile u64*)(p+0x18) = 0;
    *(volatile int*)(p+0x20) = 0;
    *(volatile int*)(p+0x24) = -1;
}
