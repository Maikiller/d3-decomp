extern void sub_140a51960(void *);
extern void sub_140175470(void *, __int64);
void * f(void *a, int flags) {
    sub_140a51960(a);
    if (flags & 1) sub_140175470(a, 144);
    return a;
}
