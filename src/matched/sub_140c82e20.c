extern int sub_140ca6bb0(char *, unsigned __int64, const char *, ...);

int sub_140c82e20(char *buf, unsigned __int64 size, int *p) {
    if (p)
        return sub_140ca6bb0(buf, size, "%p:%d", p, *p);
    return sub_140ca6bb0(buf, size, "%p", p);
}
