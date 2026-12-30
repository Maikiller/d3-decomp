extern char *sub_1401ba3b0(char *);
extern void sub_1401ba4e0(char *, __int64, char *);
char *sub_1404247a0(char *p) {
    char *q = sub_1401ba3b0(p);
    if (p+8 != q) sub_1401ba4e0(p+8, *(__int64 *)q, q+8);
    *(int *)p = -1;
    *(int *)(p+4) = 0;
    return p;
}
