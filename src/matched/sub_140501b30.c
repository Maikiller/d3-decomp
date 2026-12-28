extern void sub_140502530(char *, char *);

char *sub_140501b30(char *first, char *last, char *dst)
{
    while (first != last) {
        sub_140502530(dst, first);
        dst += 96;
        first += 96;
    }
    return dst;
}
