typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;
u8 sub_14083f960(int *f, int *l, u32 *bits)
{
    for (; f != l; ++f) {
        u64 v = *f;
        if ((bits[v >> 5] & (1u << (v & 31)))) return 1;
    }
    return 0;
}
