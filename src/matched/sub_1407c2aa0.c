typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;
void sub_1407c2aa0(char *p)
{
    *(volatile u64*)(p+0x10) = 0;
    *(volatile u64*)(p+0x28) = 0;
    *(volatile u64*)(p+0x30) = 0;
    *(volatile int*)(p+0x38) = 1;
}
