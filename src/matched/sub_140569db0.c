extern void sub_14094ff50(char *, char *);

char *sub_140569db0(char *first, char *last, char *dst)
{
    while (first != last) {
        sub_14094ff50(dst, first);
        dst += 40;
        first += 40;
    }
    return dst;
}
