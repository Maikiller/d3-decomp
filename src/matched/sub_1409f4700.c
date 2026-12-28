extern void sub_1409f4610(void *);
extern void sub_140175470(void *, __int64);
void * f(void *a, int flags) {
    sub_1409f4610(a);
    if (flags & 1) sub_140175470(a, 176);
    return a;
}
