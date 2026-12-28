extern void sub_14080f520(char *, char *);

char *sub_1406aad00(char *first, char *last, char *dst)
{
    while (first != last) {
        sub_14080f520(dst, first);
        dst += 72;
        first += 72;
    }
    return dst;
}
