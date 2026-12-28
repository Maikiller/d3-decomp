extern void sub_140154f30(void *, void *, void *, void *, void *);
void f(void **a, void *b, void *c, void *d) {
    sub_140154f30(a, b, c, d, a + 4);
}
