extern char format[];
extern void *sub_14010fe20(void *);
extern void sub_14012a6b0(void *, int, char *, void *, void *);
void f(void **a, void **b, void **c) {
    int n = *(int *)(c + 1);
    void *dst = *c;
    sub_14012a6b0(dst, n, format, *a, sub_14010fe20(*b));
}
