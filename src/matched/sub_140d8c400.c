typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
int sub_140d8c400(char *p)
{
    return *(int *)(*(char **)(p + 0x570) + 0x180) << 16;
}
