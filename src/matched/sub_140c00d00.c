typedef unsigned __int64 Size;
extern Size sub_140c00ca0(char *, Size, void *, void *);
Size sub_140c00d00(char *dst, Size n, char *src, void *p, void *q) {
    if (n > 1) {
        dst[0] = *src;
        dst[1] = 0;
    } else if (n) *dst = 0;
    return 1 + sub_140c00ca0(n > 1 ? dst + 1 : dst, n > 1 ? n - 1 : 0, p, q);
}
