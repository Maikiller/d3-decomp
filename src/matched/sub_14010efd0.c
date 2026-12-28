typedef unsigned __int64 size_t;
size_t sub_140110500(const char *);
char sub_14010fd20(const char *, const char *, size_t);

static __forceinline char *find(char *s, const char *sub, size_t len, __int64 rem);

char *sub_14010efd0(char *s, const char *sub, __int64 n)
{
    size_t len;
    if (!*sub) return s;
    len = sub_140110500(sub);
    n = n - len + 1;
    return find(s, sub, len, n > 0 ? n : 0);
}
static __forceinline char *find(char *s, const char *sub, size_t len, __int64 rem)
{
    while (*s && rem > 0) {
        if (sub_14010fd20(s, sub, len)) return s;
        ++s;
        --rem;
    }
    return 0;
}
