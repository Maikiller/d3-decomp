extern void sub_140503210(char *, char *);

char *sub_140501e60(char *first, char *last, char *dst)
{
    while (first != last) {
        sub_140503210(dst, first);
        dst += 96;
        first += 96;
    }
    return dst;
}
