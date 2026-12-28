extern void sub_14090e750(void *);
extern void sub_140175470(void *, __int64);
void * f(void *a, int flags) {
    sub_14090e750(a);
    if (flags & 1) sub_140175470(a, 192);
    return a;
}
