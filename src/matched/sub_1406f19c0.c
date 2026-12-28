extern void sub_14074a000(char *, char *);

char *sub_1406f19c0(char *first, char *last, char *dst)
{
    while (first != last) {
        sub_14074a000(dst, first);
        dst += 240;
        first += 240;
    }
    return dst;
}
