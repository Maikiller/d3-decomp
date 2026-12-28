extern unsigned char sub_140120660(char *, int, unsigned *);
unsigned char f(char *a, int b, short *out) {
    unsigned i;
    if (!sub_140120660(a, b, &i)) return 0;
    *out = *(short *)(a + 8 * i + 4);
    return 1;
}
