extern void sub_140748040(char *, char *);

char *sub_140355b50(char *first, char *last, char *dst)
{
    while (first != last) {
        sub_140748040(dst, first);
        dst += 240;
        first += 240;
    }
    return dst;
}
