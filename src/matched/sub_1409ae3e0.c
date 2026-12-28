extern void sub_1409ae1f0(void *);
extern void sub_140175470(void *, __int64);
void * f(void *a, int flags) {
    sub_1409ae1f0(a);
    if (flags & 1) sub_140175470(a, 208);
    return a;
}
