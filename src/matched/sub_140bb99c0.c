extern void sub_140bb94b0(void *);
extern void sub_140175470(void *, __int64);
void * f(void *a, int flags) {
    sub_140bb94b0(a);
    if (flags & 1) sub_140175470(a, 480);
    return a;
}
