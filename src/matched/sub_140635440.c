extern void sub_140876460(char *, char *);

char *sub_140635440(char *first, char *last, char *dst)
{
    while (first != last) {
        sub_140876460(dst, first);
        dst += 48;
        first += 48;
    }
    return dst;
}
