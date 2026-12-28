typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
u64 sub_14011fa00(u64 t)
{
    if (t <= 0x77a5d6aa8bf851ULL)
        return 0x8000000000000000ULL;
    if (t > 0x30701ffa04e87aeULL)
        return 0x7fffffffffffffffULL;
    return t * 100 + 0x5143382561530000ULL;
}
