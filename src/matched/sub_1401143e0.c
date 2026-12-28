extern char table[];
extern void sub_1401203f0(void *);
extern void sub_1401188b0(void *);
extern void sub_140175470(void *, __int64);
void f(void **a) {
    a[0] = table;
    sub_1401203f0(a+1);
    sub_1401188b0(a+6);
    void *ptr = a[6];
    a[6] = 0;
    sub_140175470(ptr, 16);
}
