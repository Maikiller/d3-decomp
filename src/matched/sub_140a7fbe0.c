extern void sub_140a7fb30(void *);
extern void sub_140175470(void *, __int64);
void * f(void *a, int flags) {
    sub_140a7fb30(a);
    if (flags & 1) sub_140175470(a, 192);
    return a;
}
