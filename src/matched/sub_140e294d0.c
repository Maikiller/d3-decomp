extern void sub_140e29430(void *);
extern void sub_140175470(void *, __int64);
void * f(void *a, int flags) {
    sub_140e29430(a);
    if (flags & 1) sub_140175470(a, 176);
    return a;
}
