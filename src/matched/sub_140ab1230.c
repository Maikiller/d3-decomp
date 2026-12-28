extern void sub_140ab0c40(void *);
extern void sub_140175470(void *, __int64);
void * f(void *a, int flags) {
    sub_140ab0c40(a);
    if (flags & 1) sub_140175470(a, 1728);
    return a;
}
