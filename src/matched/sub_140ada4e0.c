extern void sub_140ada3e0(void *);
extern void sub_140175470(void *, __int64);
void * f(void *a, int flags) {
    sub_140ada3e0(a);
    if (flags & 1) sub_140175470(a, 8);
    return a;
}
