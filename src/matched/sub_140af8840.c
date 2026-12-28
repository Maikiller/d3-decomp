typedef unsigned __int64 u64;
typedef __int64 i64;
typedef unsigned int u32;
typedef unsigned char u8;
u8 *sub_140af8840(u32 v, u8 *p)
{
    p[0] = (u8)(v | 0x80);
    if (v >= 0x80) {
        p[1] = (u8)((v >> 7) | 0x80);
        if (v >= 0x4000) {
            p[2] = (u8)((v >> 14) | 0x80);
            if (v >= 0x200000) {
                p[3] = (u8)((v >> 21) | 0x80);
                if (v >= 0x10000000) { p[4] = (u8)(v >> 28); return p + 5; }
                p[3] &= 0x7f; return p + 4;
            }
            p[2] &= 0x7f; return p + 3;
        }
        p[1] &= 0x7f; return p + 2;
    }
    p[0] &= 0x7f; return p + 1;
}
