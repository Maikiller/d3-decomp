extern void sub_1407f7dd0(char *, char *);

char *sub_140664cb0(char *first, char *last, char *dst)
{
    while (first != last) {
        sub_1407f7dd0(dst, first);
        dst += 64;
        first += 64;
    }
    return dst;
}
