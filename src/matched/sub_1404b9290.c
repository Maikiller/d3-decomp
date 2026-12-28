typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned __int64 u64;
typedef __int64 s64;
typedef struct { s64 y, d, h, m, s, ms; } R;
R sub_1404b9290(s64 *from, s64 *to)
{
    R r;
    r.y = 0; r.d = 0; r.h = 0; r.m = 0; r.s = 0; r.ms = 0;
    if (*to > *from) {
        s64 d = *to - *from;
        r.y = d / 31536000000000000LL;
        d %= 31536000000000000LL;
        r.d = d / 86400000000000LL;
        d %= 86400000000000LL;
        r.h = d / 3600000000000LL;
        d %= 3600000000000LL;
        r.m = d / 60000000000LL;
        d %= 60000000000LL;
        r.s = d / 1000000000LL;
        d %= 1000000000LL;
        r.ms = d / 1000000LL;
    }
    return r;
}
