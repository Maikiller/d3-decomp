int sub_140110f80(char *, unsigned long long, const char *, void *);
int sub_140110f10(char *d, unsigned int n, const char *f, void *ap)
{
    int r;
    if (!f) {
        if (n) *d = 0;
        return 0;
    }
    r = sub_140110f80(d, n, f, ap);
    d[n - 1] = 0;
    return r;
}
