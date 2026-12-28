extern void sub_14095b250(char *, char *);

char *sub_1405dee50(char *first, char *last, char *dst)
{
    while (first != last) {
        sub_14095b250(dst, first);
        dst += 48;
        first += 48;
    }
    return dst;
}
