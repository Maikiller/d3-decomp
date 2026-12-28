typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;
void sub_1407c25d0(char *p)
{
    *(u64*)(p+0x14) = 0;
    *(u8*)(p+0x1c) = 0;
    *(int*)(p+0x20) = 0;
    *(int*)(p+0x10) = 0;
}

void sub_1407c25d0_b(char *p)
{
    *(u64*)(p+0x10) = 0;
    *(u64*)(p+0x18) = 0;
    *(u64*)(p+0x20) = 0;
    *(int*)(p+0x28) = 0;
}
