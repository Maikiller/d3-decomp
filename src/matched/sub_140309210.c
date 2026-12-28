extern void sub_14017da80(char *, char *);

char *sub_140309210(char *first, char *last, char *dst)
{
    while (first != last) {
        sub_14017da80(dst, first);
        dst += 24;
        first += 24;
    }
    return dst;
}
