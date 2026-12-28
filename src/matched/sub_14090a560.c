extern void sub_14090a180(void *);
extern void sub_140175470(void *, __int64);
void * f(void *a, int flags) {
    sub_14090a180(a);
    if (flags & 1) sub_140175470(a, 144);
    return a;
}
