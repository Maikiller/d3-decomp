extern void sub_140851c50(void *);
extern void sub_140175470(void *, __int64);
void * f(void *a, int flags) {
    sub_140851c50(a);
    if (flags & 1) sub_140175470(a, 216);
    return a;
}
