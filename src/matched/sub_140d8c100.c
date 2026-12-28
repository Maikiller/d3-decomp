typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
void sub_140d8c100(char *p, u64 *len, u8 **ptr)
{
    *len = (*(u8 **)(p + 0x570))[0xb3];
    *ptr = *(u8 **)(p + 0x570) + 0x14c;
}
