extern void sub_1409a4ac0(char *, char *);

char *sub_14064eae0(char *first, char *last, char *dst)
{
    while (first != last) {
        sub_1409a4ac0(dst, first);
        dst += 80;
        first += 80;
    }
    return dst;
}
