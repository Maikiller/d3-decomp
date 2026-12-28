char sub_140112b80(void *);
char sub_140112750(char *s, unsigned long long *out)
{
    unsigned long long *p = (unsigned long long *)(s + 0xc);
    char r = sub_140112b80(p);
    if (!r) return r;
    *out = *p;
    return 1;
}
