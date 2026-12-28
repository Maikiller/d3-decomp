extern void sub_140b81630(void *);
extern void sub_140175470(void *, __int64);
void * f(void *a, int flags) {
    sub_140b81630(a);
    if (flags & 1) sub_140175470(a, 608);
    return a;
}
