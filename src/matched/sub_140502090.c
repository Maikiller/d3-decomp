extern void sub_1405032d0(char *, char *);

char *sub_140502090(char *first, char *last, char *dst)
{
    while (first != last) {
        sub_1405032d0(dst, first);
        dst += 232;
        first += 232;
    }
    return dst;
}
