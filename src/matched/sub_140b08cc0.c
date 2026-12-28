extern void sub_140b08730(void *);
extern void sub_140175470(void *, __int64);
void * f(void *a, int flags) {
    sub_140b08730(a);
    if (flags & 1) sub_140175470(a, 120);
    return a;
}
