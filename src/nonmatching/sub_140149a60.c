extern void sub_1401410c0(void *, void *, void *);
void f(int **a, int value) {
    for (int *p = a[0]; p != a[1]; ++p) {
        if (*p == value) return;
    }
    if (a[1] != a[2]) {
        *a[1] = value;
        ++a[1];
    } else {
        sub_1401410c0(a, a[1], &value);
    }
}
