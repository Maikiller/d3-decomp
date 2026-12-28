extern void sub_1409a49f0(char *, char *);

char *sub_140df3990(char *first, char *last, char *dst)
{
    while (first != last) {
        sub_1409a49f0(dst, first);
        dst += 64;
        first += 64;
    }
    return dst;
}
