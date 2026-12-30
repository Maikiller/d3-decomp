extern void *g_1413e03d0;
extern void sub_1401895e0(char *, void *, void *, int, void *, int);
char *sub_1401893b0(char *p, void *a, int b, void *c, int d, int e, int f) {
    sub_1401895e0(p, a, g_1413e03d0, b, c, d);
    *(int *)(p + 0x44) = e;
    *(int *)(p + 0x78) = f;
    return p;
}
