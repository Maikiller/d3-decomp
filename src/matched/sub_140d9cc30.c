typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
void sub_140d9cc30(u8 *p, unsigned __int64 n)
{
    for (; n; n--, p++) {
        u32 a = *p;
        a = ((a >> 1) & 0x55) | ((a & 0x55) << 1);
        a = ((a >> 2) & 0x33) | ((a & 0x33) << 2);
        *p = (u8)(((a >> 4) & 0xf) | (a << 4));
    }
}
