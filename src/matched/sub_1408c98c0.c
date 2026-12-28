extern void sub_1405dc4a0(char *, char *);

char *sub_1408c98c0(char *first, char *last, char *dst)
{
    while (first != last) {
        sub_1405dc4a0(dst, first);
        dst += 16;
        first += 16;
    }
    return dst;
}
