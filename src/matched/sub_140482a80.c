extern void sub_1407fad30(char *, char *);

char *sub_140482a80(char *first, char *last, char *dst)
{
    while (first != last) {
        sub_1407fad30(dst, first);
        dst += 88;
        first += 88;
    }
    return dst;
}
