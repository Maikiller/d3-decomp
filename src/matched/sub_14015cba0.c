extern void *ptr;
extern void sub_1401477e0(void *);
extern void sub_140175be0(void *, int);
void f(void) {
    sub_1401477e0(ptr);
    sub_140175be0(ptr, 2);
    ptr = 0;
}
