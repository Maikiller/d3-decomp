extern unsigned __int64 sub_140110400(const char *);
unsigned char sub_14010fb50(const char *s, unsigned __int64 max, unsigned __int64 *cnt)
{
    *cnt = 0;
    while (max && s && *s) {
        unsigned __int64 n = sub_140110400(s), k;
        s++;
        if (!n) return 0;
        max--;
        for (k = n - 1; k; k--) {
            if (!max) return 0;
            max--;
            if ((*s++ & 0xc0) != 0x80) return 0;
        }
        ++*cnt;
    }
    return 1;
}
