extern void *sub_140c7437a(void *, const void *, unsigned __int64);
char *sub_140141070(const char *first, const char *last, char *dest) {
    unsigned __int64 n = last - first;
    sub_140c7437a(dest, first, n);
    return dest + n;
}
