extern void sub_140175470(void *, __int64);
extern void sub_1409246a0(void *);
void f(void **a) {
    void *ptr = *a;
    if (ptr) {
        sub_1409246a0(ptr);
        sub_140175470(ptr, 32);
    }
}
