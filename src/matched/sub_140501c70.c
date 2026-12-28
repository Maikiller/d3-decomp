extern void sub_140502650(char *, char *);

char *sub_140501c70(char *first, char *last, char *dst)
{
    while (first != last) {
        sub_140502650(dst, first);
        dst += 232;
        first += 232;
    }
    return dst;
}
