extern void sub_14011a9c0(void *), sub_14011b100(void *);
void f(void **a) {
    if (*a) {
        sub_14011a9c0(*a);
        sub_14011b100((unsigned __int64)a[4] > 15 ? a[1] : a+1);
    }
}
