extern void sub_14089bfc0(char *, char *);

char *sub_14044cf80(char *first, char *last, char *dst)
{
    while (first != last) {
        sub_14089bfc0(dst, first);
        dst += 40;
        first += 40;
    }
    return dst;
}
