typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
int sub_1401265c0(u16 *p)
{
    if (*p == 0x10b)
        return 1;
    if (*p == 0x20b)
        return 2;
    return 0;
}
