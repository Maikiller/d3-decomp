extern void sub_140160690(void *);
extern void sub_140175470(void *, __int64);
void f(void **a) {
    sub_140160690(a);
    void *obj = *a;
    *a = 0;
    sub_140175470(obj, 16);
}
