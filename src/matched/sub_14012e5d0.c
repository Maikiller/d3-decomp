extern void sub_140175470(void *, __int64);
extern void sub_140114560(void *);
void f(void **a) {
    void *ptr = *a;
    if (ptr) {
        sub_140114560(ptr);
        sub_140175470(ptr, 32);
    }
}
