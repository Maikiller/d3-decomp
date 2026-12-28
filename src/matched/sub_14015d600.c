typedef void (*Callback)(void *);
void f(void ***a) {
    *a[5] = (char *)a[7] + 28;
    if (a[5][13]) ((Callback ***)a[5][13])[0][7](a[5][13]);
}
