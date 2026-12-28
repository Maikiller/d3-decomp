typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
u64 sub_1409260a0(char *s)
{
    u64 n = 0; int c = *s++;
    while (c) { n += (c & 0xc0) != 0x80; c = *s++; }
    return n;
}
