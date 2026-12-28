extern void sub_14020c0b0(char *, char *);

char *sub_14020a950(char *first, char *last, char *dst)
{
    while (first != last) {
        sub_14020c0b0(dst, first);
        dst += 128;
        first += 128;
    }
    return dst;
}
