extern void sub_14015d450(void *);
bool f(void **a, void *b) {
    if (*a && !*((char *)a + 88)) return false;
    a[6] = b;
    sub_14015d450(a);
    return true;
}
