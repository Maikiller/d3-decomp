extern void sub_14089c460(char *, char *);

char *sub_14044de50(char *first, char *last, char *dst)
{
    while (first != last) {
        sub_14089c460(dst, first);
        dst += 40;
        first += 40;
    }
    return dst;
}
