typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
int sub_140123950(u64 x)
{
    int n = 0, i;
    u64 m = 0x8000000000000000ULL;
    for (i = 0; i < 64; i++) {
        n += (x & m) != 0;
        m >>= 1;
    }
    return n;
}
