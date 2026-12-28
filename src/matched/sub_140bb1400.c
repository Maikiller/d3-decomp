extern void sub_140bb1090(void *);
extern void sub_140175470(void *, __int64);
void * f(void *a, int flags) {
    sub_140bb1090(a);
    if (flags & 1) sub_140175470(a, 1384);
    return a;
}
