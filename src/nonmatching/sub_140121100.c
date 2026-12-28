extern char label[];
extern void sub_140175be0(void *, int, char *, int, char *);
void f(void **a) {
    if (*a) sub_140175be0(*a, 0, label, 0, label);
    a[0] = a[1] = a[2] = 0;
}
