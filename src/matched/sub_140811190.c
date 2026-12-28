extern void sub_140810420(void *);
extern void sub_140175470(void *, __int64);
void * f(void *a, int flags) {
    sub_140810420(a);
    if (flags & 1) sub_140175470(a, 120);
    return a;
}
