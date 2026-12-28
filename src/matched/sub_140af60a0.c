extern void sub_140af6010(void *);
extern void sub_140175470(void *, __int64);
void * f(void *a, int flags) {
    sub_140af6010(a);
    if (flags & 1) sub_140175470(a, 8);
    return a;
}
