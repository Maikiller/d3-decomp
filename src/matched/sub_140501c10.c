extern void sub_1405026b0(char *, char *);

char *sub_140501c10(char *first, char *last, char *dst)
{
    while (first != last) {
        sub_1405026b0(dst, first);
        dst += 232;
        first += 232;
    }
    return dst;
}
