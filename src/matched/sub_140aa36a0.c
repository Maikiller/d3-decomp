extern void sub_140aa3620(void *);
extern void sub_140175470(void *, __int64);
void * f(void *a, int flags) {
    sub_140aa3620(a);
    if (flags & 1) sub_140175470(a, 64);
    return a;
}
