extern void sub_140df4760(void *);
extern void sub_140175470(void *, __int64);
void * f(void *a, int flags) {
    sub_140df4760(a);
    if (flags & 1) sub_140175470(a, 600);
    return a;
}
