extern void sub_1401bc220(void *,void *);
char *sub_140264740(char *src, char *end, char *dst) {
    for (; src != end; dst += 0x10, src += 0x10) {
        *(int *)dst = *(int *)src;
        sub_1401bc220(dst + 0x8, src + 0x8);
    }
    return dst;
}
