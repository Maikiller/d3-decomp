extern void sub_14080f320(char *, char *);

char *sub_140631200(char *first, char *last, char *dst)
{
    while (first != last) {
        sub_14080f320(dst, first);
        dst += 48;
        first += 48;
    }
    return dst;
}
