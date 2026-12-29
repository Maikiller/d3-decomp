int sub_1409003b0(char*, size_t, const char*, ...);
__int64 sub_140bff4d0(char *p, size_t n, int i, char *s) {
    if (s) return sub_1409003b0(p, n, "%s/data.%03d", s, i);
    return sub_1409003b0(p, n, "data.%03d", i);
}
