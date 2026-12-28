extern void sub_140e168c0(void *);
extern void sub_140175470(void *, __int64);
void * f(void *a, int flags) {
    sub_140e168c0(a);
    if (flags & 1) sub_140175470(a, 1632);
    return a;
}
