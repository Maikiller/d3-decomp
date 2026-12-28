extern void sub_140a8db90(void *);
extern void sub_140175470(void *, __int64);
void * f(void *a, int flags) {
    sub_140a8db90(a);
    if (flags & 1) sub_140175470(a, 8);
    return a;
}
