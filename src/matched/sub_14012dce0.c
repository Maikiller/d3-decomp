extern void sub_14013be00(void *, int, bool);
void * f(void **a, int *b) {
    *(int *)a = 0;
    a[1] = 0;
    sub_14013be00(a, *b, true);
    return a;
}
