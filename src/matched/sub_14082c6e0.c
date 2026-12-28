extern void sub_14082ca40(char *, char *);

char *sub_14082c6e0(char *first, char *last, char *dst)
{
    while (first != last) {
        sub_14082ca40(dst, first);
        dst += 40;
        first += 40;
    }
    return dst;
}
