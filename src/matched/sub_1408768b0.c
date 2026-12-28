extern void sub_140876660(void *);
extern void sub_140175470(void *, __int64);
void * f(void *a, int flags) {
    sub_140876660(a);
    if (flags & 1) sub_140175470(a, 200);
    return a;
}
