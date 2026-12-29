extern "C" unsigned __int64 sub_140c1d950(char *, unsigned __int64, void *);
extern "C" unsigned __int64 sub_140b9a120(char *, unsigned __int64, void *, void *);
unsigned __int64 sub_140c219e0(char *p, unsigned __int64 size, void **a, void *b, void *c)
{
    unsigned __int64 n = sub_140c1d950(p, size, *a);
    return n + sub_140b9a120(n < size ? p + n : p, n < size ? size - n : 0, b, c);
}
