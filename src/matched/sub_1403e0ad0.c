extern void sub_14026d590(char *, char *);

char *sub_1403e0ad0(char *first, char *last, char *dst)
{
    while (first != last) {
        sub_14026d590(dst, first);
        dst += 16;
        first += 16;
    }
    return dst;
}
