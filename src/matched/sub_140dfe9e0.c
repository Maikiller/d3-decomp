extern void sub_14095b420(char *, char *);

char *sub_140dfe9e0(char *first, char *last, char *dst)
{
    while (first != last) {
        sub_14095b420(dst, first);
        dst += 40;
        first += 40;
    }
    return dst;
}
