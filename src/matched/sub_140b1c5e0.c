typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
char *sub_140b1c5e0(int v, char *b)
{
    char *p = b + 11;
    *p = 0; p--;
    if (v >= 0) {
        char *r;
        do { r = p; *p-- = (char)((u32)v % 10 + '0'); v = (u32)v / 10; } while (v > 0);
        return r;
    }
    if (v > -10) {
        *p-- = (char)('0' - v);
        *p = '-';
        return p;
    }
    v = -10 - v;
    *p-- = (char)(v % 10 + '0');
    v = v / 10 + 1;
    do { *p-- = (char)(v % 10 + '0'); v /= 10; } while (v > 0);
    *p = '-';
    return p;
}
