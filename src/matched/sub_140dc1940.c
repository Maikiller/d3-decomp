void sub_140dc1b00(void *, void *);
int sub_140dc1940(char *p, void *q) {
    if (!p || !q) return -1;
    sub_140dc1b00(q, p + 0xe130);
    return 0;
}
