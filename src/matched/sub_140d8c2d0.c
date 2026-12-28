typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
int sub_140d8c2d0(char *p)
{
    return *(u16 *)(*(char **)(*(char **)(p + 8) + 0x80) + 0x1a) << 16;
}
