extern void sub_14012a020(void *, void *, int, void *, void *);
void f(void **a, void *b) {
    sub_14012a020(b, *a, *(int *)(a+1), a+35, a+36);
}
