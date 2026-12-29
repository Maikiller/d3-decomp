void *sub_140c74374(void *, const void *, unsigned __int64);
char sub_140154ea0(void *, unsigned *, void *, unsigned);

char sub_140154f00(void *dst, unsigned *len, void *src, unsigned n)
{
    if (n == *len) {
        if (dst != src)
            sub_140c74374(dst, src, n);
        return 1;
    }
    return sub_140154ea0(dst, len, src, n);
}
