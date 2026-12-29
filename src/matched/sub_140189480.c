extern void sub_1401895e0(void *, void *, void *, int, void *, int);
extern void *g_1413e03f8;

char *sub_140189480(char *p, void *a, int b, void *c, int d) {
    sub_1401895e0(p, a, g_1413e03f8, b, c, 1);
    *(int *)(p + 0x60) = d;
    return p;
}
