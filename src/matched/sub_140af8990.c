typedef unsigned __int64 u64;
typedef __int64 i64;
typedef unsigned int u32;
typedef unsigned char u8;
u8 *sub_140af8990(u64 v, u8 *t)
{
    u32 p0 = (u32)v, p1 = (u32)(v >> 28), p2 = (u32)(v >> 56);
    int size;
    if (p2 == 0) {
        if (p1 == 0) {
            if (p0 < (1 << 14)) {
                if (p0 < (1 << 7)) { size = 1; goto s1; } else { size = 2; goto s2; }
            } else {
                if (p0 < (1 << 21)) { size = 3; goto s3; } else { size = 4; goto s4; }
            }
        } else {
            if (p1 < (1 << 14)) {
                if (p1 < (1 << 7)) { size = 5; goto s5; } else { size = 6; goto s6; }
            } else {
                if (p1 < (1 << 21)) { size = 7; goto s7; } else { size = 8; goto s8; }
            }
        }
    } else {
        if (p2 < (1 << 7)) { size = 9; goto s9; } else { size = 10; goto s10; }
    }
s10: t[9] = (u8)((p2 >> 7) | 0x80);
s9:  t[8] = (u8)(p2 | 0x80);
s8:  t[7] = (u8)((p1 >> 21) | 0x80);
s7:  t[6] = (u8)((p1 >> 14) | 0x80);
s6:  t[5] = (u8)((p1 >> 7) | 0x80);
s5:  t[4] = (u8)(p1 | 0x80);
s4:  t[3] = (u8)((p0 >> 21) | 0x80);
s3:  t[2] = (u8)((p0 >> 14) | 0x80);
s2:  t[1] = (u8)((p0 >> 7) | 0x80);
s1:  t[0] = (u8)(p0 | 0x80);
    t[size - 1] &= 0x7f;
    return t + size;
}
