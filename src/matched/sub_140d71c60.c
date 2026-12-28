typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64;
u32 sub_140d71c60(u32 hi, u32 lo, u32 y) {
    u32 r, q;
    int i;
    q = 0;
    r = hi;
    if (r >= y) return (u32)0x7FFFFFFFL;
    i = 32;
    do {
        r <<= 1;
        q <<= 1;
        r |= lo >> 31;
        if (r >= y) { r -= y; q |= 1; }
        lo <<= 1;
    } while (--i);
    return q;
}
