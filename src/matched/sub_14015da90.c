extern void sub_14015d770(void *, void *, int, int, void *);
void f(__int64 *a, void *b, char *out) {
    *out = 0;
    sub_14015d770(a, b, *(int *)(a+7) - 1, a[6] % *((int *)a+11), out);
}
