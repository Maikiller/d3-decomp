extern void sub_14026d980(char *, char *);

char *sub_1403e0db0(char *first, char *last, char *dst)
{
    while (first != last) {
        sub_14026d980(dst, first);
        dst += 16;
        first += 16;
    }
    return dst;
}
