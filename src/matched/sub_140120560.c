extern void (*release)(void *, int, void *);
void f(void **p) {
    release(*p, 1, 0);
}
