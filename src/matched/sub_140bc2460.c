extern void sub_140bc2410(void *);
extern void sub_140175470(void *, __int64);
void * f(void *a, int flags) {
    sub_140bc2410(a);
    if (flags & 1) sub_140175470(a, 360);
    return a;
}
