typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
u64 sub_14010f400(char *d, const char *s, u64 n)
{
    char *p, *end;
    if (!n || !d)
        return 0;
    end = d + n - 1;
    p = d;
    while (p <= end) {
        if (!*p) {
            if (s) {
                while (p < end) {
                    char c = *s++;
                    if (!c)
                        break;
                    *p++ = c;
                }
                *p = 0;
            }
            return p - d;
        }
        p++;
    }
    return p - d;
}
