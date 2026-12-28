int sub_140bfe5d0(void *, void *, int, char *);
int sub_140be9530(char *p, void *a, int b, char *ok) {
    *ok = 0;
    int e = sub_140bfe5d0(p + 0x58, a, b, ok);
    if (!e) *ok = 1;
    return e;
}
