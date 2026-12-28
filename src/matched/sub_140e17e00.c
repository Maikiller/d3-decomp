extern void sub_140e17cb0(void *);
extern void sub_140175470(void *, __int64);
void * f(void *a, int flags) {
    sub_140e17cb0(a);
    if (flags & 1) sub_140175470(a, 464);
    return a;
}
