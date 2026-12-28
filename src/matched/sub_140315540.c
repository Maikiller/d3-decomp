extern void sub_14017dba0(void *,void *);
char *sub_140315540(char *src, char *end, char *dst) {
    for (; src != end; dst += 0x20, src += 0x20) {
        *(int *)dst = *(int *)src;
        sub_14017dba0(dst + 0x8, src + 0x8);
    }
    return dst;
}
