extern void sub_1407f7820(char *, char *);

char *sub_1404828d0(char *first, char *last, char *dst)
{
    while (first != last) {
        sub_1407f7820(dst, first);
        dst += 88;
        first += 88;
    }
    return dst;
}
