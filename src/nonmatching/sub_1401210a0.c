extern char label[];
extern void sub_140175be0(void *, int, char *, int, char *);
void f(__int64 *a) {
    if (a[4] > 15) sub_140175be0((void *)a[1], 0, label, 0, label);
    a[3] = 0;
    a[4] = 15;
    *(char *)(a + 1) = 0;
}
