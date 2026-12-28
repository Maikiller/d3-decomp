extern void sub_1407f7a80(char *, char *);

char *sub_140664c60(char *first, char *last, char *dst)
{
    while (first != last) {
        sub_1407f7a80(dst, first);
        dst += 72;
        first += 72;
    }
    return dst;
}
