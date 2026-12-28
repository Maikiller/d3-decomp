extern void sub_14015c540(void *, int, int);
void f(char **a, unsigned b, char v) {
    if (a[81] && (*((int *)a + 77) & 512)) sub_14015c540(a[81], b, v);
    else if (!a[81]) a[83][58ULL * b + 56] = v;
}
