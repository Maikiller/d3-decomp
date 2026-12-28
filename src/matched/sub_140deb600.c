extern void sub_140934b00(char *, char *);

char *sub_140deb600(char *first, char *last, char *dst)
{
    while (first != last) {
        sub_140934b00(dst, first);
        dst += 40;
        first += 40;
    }
    return dst;
}
