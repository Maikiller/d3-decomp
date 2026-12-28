extern void sub_1409a4ff0(char *, char *);

char *sub_140df4250(char *first, char *last, char *dst)
{
    while (first != last) {
        sub_1409a4ff0(dst, first);
        dst += 64;
        first += 64;
    }
    return dst;
}
