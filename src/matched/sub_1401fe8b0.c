extern void sub_1401ffcf0(char *, char *);

char *sub_1401fe8b0(char *first, char *last, char *dst)
{
    while (first != last) {
        sub_1401ffcf0(dst, first);
        dst += 13040;
        first += 13040;
    }
    return dst;
}
