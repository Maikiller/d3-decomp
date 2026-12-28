extern void sub_140b32c10(char *, char *);

char *sub_140b30570(char *first, char *last, char *dst)
{
    while (first != last) {
        sub_140b32c10(dst, first);
        dst += 80;
        first += 80;
    }
    return dst;
}
