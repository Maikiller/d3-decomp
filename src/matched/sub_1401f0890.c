extern void sub_1401f0a60(char *, char *);

char *sub_1401f0890(char *first, char *last, char *dst)
{
    while (first != last) {
        sub_1401f0a60(dst, first);
        dst += 88;
        first += 88;
    }
    return dst;
}
