extern void sub_140503400(char *, char *);

char *sub_140501f00(char *first, char *last, char *dst)
{
    while (first != last) {
        sub_140503400(dst, first);
        dst += 232;
        first += 232;
    }
    return dst;
}
