extern void sub_140159670(void *, void *, int);
void f(void **a, void *b, int c, void *d, int e) {
    sub_140159670(a[0], b, c);
    sub_140159670(a[1], d, e);
}
