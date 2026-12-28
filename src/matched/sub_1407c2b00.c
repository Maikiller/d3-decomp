typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;
void sub_1407c2b00(char *p)
{
    *(u64*)(p+0x14) = 0;
    *(int*)(p+0x1c) = 0;
    *(u64*)(p+0x38) = 0;
    *(u64*)(p+0x40) = 0;
    *(int*)(p+0x10) = 0;
}
