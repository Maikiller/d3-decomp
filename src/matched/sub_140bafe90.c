typedef unsigned __int64 u64;
extern u64 sub_140c1d950(char *, u64, u64);
extern u64 sub_140baff70(char *, u64, void *, void *, void *, void *);
u64 sub_140bafe90(char *base, u64 len, u64 *pp, void *a, void *b, void *c, void *d) {
    u64 n = sub_140c1d950(base, len, *pp);
    u64 rem = n < len ? len - n : 0;
    char *cur = n < len ? base + n : base;
    return sub_140baff70(cur, rem, a, b, c, d) + n;
}
