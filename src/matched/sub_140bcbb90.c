extern void sub_140bcbb00(void *);
extern void sub_140175470(void *, __int64);
void * f(void *a, int flags) {
    sub_140bcbb00(a);
    if (flags & 1) sub_140175470(a, 264);
    return a;
}
