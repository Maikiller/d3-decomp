extern void sub_140813fc0(char *, char *);

char *sub_1406ac010(char *first, char *last, char *dst)
{
    while (first != last) {
        sub_140813fc0(dst, first);
        dst += 72;
        first += 72;
    }
    return dst;
}
