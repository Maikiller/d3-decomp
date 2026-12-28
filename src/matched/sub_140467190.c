extern void sub_1407f7f30(char *, char *);

char *sub_140467190(char *first, char *last, char *dst)
{
    while (first != last) {
        sub_1407f7f30(dst, first);
        dst += 48;
        first += 48;
    }
    return dst;
}
