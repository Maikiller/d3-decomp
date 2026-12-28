extern void sub_140175470(void *, __int64);
extern void sub_14013d650(void *);
void f(void **a) {
    sub_14013d650(a);
    void *old = *a;
    *a = 0;
    sub_140175470(old, 16);
}
