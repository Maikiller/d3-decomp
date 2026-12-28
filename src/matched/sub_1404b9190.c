typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned __int64 u64;
typedef __int64 s64;
typedef struct { u64 y, d, h, m, s, ms; } R;
R sub_1404b9190(u64 *from, u64 *to)
{
    R r;
    r.y = 0; r.d = 0; r.h = 0; r.m = 0; r.s = 0; r.ms = 0;
    if (*to > *from) {
        u64 d = *to - *from;
        r.y = d / 31536000000000ULL;
        d %= 31536000000000ULL;
        r.d = d / 86400000000ULL;
        d %= 86400000000ULL;
        r.h = d / 3600000000ULL;
        d %= 3600000000ULL;
        r.m = d / 60000000ULL;
        d %= 60000000ULL;
        r.s = d / 1000000ULL;
        d %= 1000000ULL;
        r.ms = d / 1000ULL;
    }
    return r;
}
