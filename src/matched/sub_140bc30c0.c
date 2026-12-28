extern void sub_140bc3030(void *);
extern void sub_140175470(void *, __int64);
void * f(void *a, int flags) {
    sub_140bc3030(a);
    if (flags & 1) sub_140175470(a, 352);
    return a;
}
