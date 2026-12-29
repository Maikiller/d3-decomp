extern int sub_1406fd430(char *, int *);
void sub_1406fd4b0(char *p, int *src, int *out) {
    int flags = *(volatile int *)(src + 2);
    int v = *(volatile int *)src;
    if ((unsigned char)flags & 2)
        v = sub_1406fd430(p, src);
    out[0] = *(int *)(p + 0x50);
    out[1] = v;
}
