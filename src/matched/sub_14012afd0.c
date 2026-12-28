extern void sub_14013c7a0(void *, void *), sub_14013b4c0(void), sub_14011b690(void *, void *);
void f(void **a, void *b) {
    sub_14013c7a0(a, b);
    sub_14013b4c0();
    sub_14011b690(*a, b);
}
