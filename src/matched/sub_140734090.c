extern void sub_1401895e0(void *, const char *, void *, int, const char *, int);
extern void *g_1413fc218;
char *sub_140734090(char *p, const char *name, int n, int value) {
    sub_1401895e0(p, name, g_1413fc218, n, 0, 0);
    *(int *)(p+0x40) = value;
    return p;
}
