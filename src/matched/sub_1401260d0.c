extern void sub_140175470(void *, __int64);
extern char table[];
void * f(void **a, int flags) {
    *a = table;
    if (flags & 1) sub_140175470(a, 8);
    return a;
}
