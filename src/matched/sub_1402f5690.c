extern void sub_1402a3150(char *, char *);

char *sub_1402f5690(char *first, char *last, char *dst)
{
    while (first != last) {
        sub_1402a3150(dst, first);
        dst += 720;
        first += 720;
    }
    return dst;
}
