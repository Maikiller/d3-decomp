extern void sub_1409b4a40(void *);
extern void sub_140175470(void *, __int64);
void * f(void *a, int flags) {
    sub_1409b4a40(a);
    if (flags & 1) sub_140175470(a, 120);
    return a;
}
