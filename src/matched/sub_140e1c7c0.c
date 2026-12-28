extern void sub_140175470(void *, __int64);
extern void sub_140ed43b0(void *);
void f(void **a) {
    void *ptr = *a;
    if (ptr) {
        sub_140ed43b0(ptr);
        sub_140175470(ptr, 32);
    }
}
