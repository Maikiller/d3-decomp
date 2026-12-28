extern void sub_140851c10(void *);
extern void sub_140175470(void *, __int64);
void * f(void *a, int flags) {
    sub_140851c10(a);
    if (flags & 1) sub_140175470(a, 64);
    return a;
}
