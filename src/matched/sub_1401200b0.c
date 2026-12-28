typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
int sub_1401200b0(i64 ns)
{
    if (ns <= (i64)0xd50f4e30adbd0000ULL)
        return (int)0x80000000;
    if (ns >= 0x10aa183072223600LL)
        return 0x7fffffff;
    return (int)((ns + 0xd234ccf52430000LL) / 1000000000);
}
