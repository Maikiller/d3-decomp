extern void sub_140153a50(void *, unsigned);
void f(__int64 **a, unsigned i) {
    a[6][3ULL * i] = -1;
    *((char *)(a[6] + 3ULL * i + 1)) = 0;
    sub_140153a50(a, i);
}
