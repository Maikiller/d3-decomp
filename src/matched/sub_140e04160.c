extern void sub_140e03780(void *);
extern void sub_140175470(void *, __int64);
void * f(void *a, int flags) {
    sub_140e03780(a);
    if (flags & 1) sub_140175470(a, 1632);
    return a;
}
