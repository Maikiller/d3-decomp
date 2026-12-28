extern void sub_140e1c7f0(void *);
extern void sub_140175470(void *, __int64);
void * f(void *a, int flags) {
    sub_140e1c7f0(a);
    if (flags & 1) sub_140175470(a, 632);
    return a;
}
