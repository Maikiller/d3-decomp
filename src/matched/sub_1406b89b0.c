extern void sub_140950000(char *, char *);

char *sub_1406b89b0(char *first, char *last, char *dst)
{
    while (first != last) {
        sub_140950000(dst, first);
        dst += 48;
        first += 48;
    }
    return dst;
}
