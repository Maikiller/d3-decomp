extern void *(*getValue)(int);
extern void (*release)(void *, void *);
void f(void *a) {
    if (a) release(a, getValue(2));
}
