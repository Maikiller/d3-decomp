extern void sub_1409a5030(char *, char *);

char *sub_140df42a0(char *first, char *last, char *dst)
{
    while (first != last) {
        sub_1409a5030(dst, first);
        dst += 80;
        first += 80;
    }
    return dst;
}
