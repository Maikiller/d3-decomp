extern void sub_1409a69b0(char *, char *);

char *sub_140907940(char *first, char *last, char *dst)
{
    while (first != last) {
        sub_1409a69b0(dst, first);
        dst += 48;
        first += 48;
    }
    return dst;
}
