typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
i64 sub_140d8f150(char *p)
{
    return *(u64 **)(p + 0x190) - (u64 *)(p + 0x10);
}
