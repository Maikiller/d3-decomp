extern void sub_14095c880(char *, char *);

char *sub_140e01050(char *first, char *last, char *dst)
{
    while (first != last) {
        sub_14095c880(dst, first);
        dst += 40;
        first += 40;
    }
    return dst;
}
