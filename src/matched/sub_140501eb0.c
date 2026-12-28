extern void sub_14020c0f0(char *, char *);

char *sub_140501eb0(char *first, char *last, char *dst)
{
    while (first != last) {
        sub_14020c0f0(dst, first);
        dst += 104;
        first += 104;
    }
    return dst;
}
