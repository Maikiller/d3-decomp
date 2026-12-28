extern void sub_14013be00(void *, int, bool);
void * f(void **a, int b, bool c) {
    *(int *)a = 0;
    a[1] = 0;
    sub_14013be00(a, b, c);
    return a;
}
