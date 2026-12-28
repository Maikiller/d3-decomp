extern void sub_14015cf30(void *);
void f(void **a) {
    if (a[0] != a[1]) {
        a[1] = a[0];
        sub_14015cf30(a);
    }
}
