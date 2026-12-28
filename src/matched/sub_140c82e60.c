extern int sub_140ca6bb0(char *, unsigned __int64, const char *, ...);

int sub_140c82e60(char *buf, unsigned __int64 size, int *p) {
    if (p)
        return sub_140ca6bb0(buf, size, "%p:%u", p, *p);
    return sub_140ca6bb0(buf, size, "%p", p);
}
