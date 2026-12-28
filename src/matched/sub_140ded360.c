extern void sub_140decbf0(void *);
extern void sub_140175470(void *, __int64);
void * f(void *a, int flags) {
    sub_140decbf0(a);
    if (flags & 1) sub_140175470(a, 424);
    return a;
}
