typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;
void sub_1407c2810(char *p)
{
    *(u64*)(p+0x10) = 0;
    *(u64*)(p+0x18) = 0;
    *(u16*)(p+0x20) = 0;
}
