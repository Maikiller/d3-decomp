extern char empty[];
extern void *memchr(const void *, int, unsigned __int64);
extern __int64 sub_14010fee0(char *, int);
char * f(char *a, __int64 n) {
    if (!memchr(a, 0, n)) return empty;
    __int64 len = sub_14010fee0(a, 0x7fffffff);
    return len ? (char *)(len + 1) : a;
}
