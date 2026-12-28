extern void sub_1408e8f70(void *);
extern void sub_140175470(void *, __int64);
void * f(void *a, int flags) {
    sub_1408e8f70(a);
    if (flags & 1) sub_140175470(a, 120);
    return a;
}
