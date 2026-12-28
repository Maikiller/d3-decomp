extern void sub_140842fa0(char *, char *);

char *sub_1403150c0(char *first, char *last, char *dst)
{
    while (first != last) {
        sub_140842fa0(dst, first);
        dst += 80;
        first += 80;
    }
    return dst;
}
