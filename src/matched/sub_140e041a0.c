extern void sub_140e03af0(void *);
extern void sub_140175470(void *, __int64);
void * f(void *a, int flags) {
    sub_140e03af0(a);
    if (flags & 1) sub_140175470(a, 336);
    return a;
}
