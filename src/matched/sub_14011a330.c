extern char label[];
extern void sub_140175be0(void *, int, char *, int, char *);
void f(__int64 *a) {
    if (a[3] > 15) sub_140175be0((void *)a[0], 0, label, 0, label);
    a[2] = 0;
    a[3] = 15;
    *(char *)(a + 0) = 0;
}
