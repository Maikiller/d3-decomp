extern void sub_140175470(void *, __int64);
extern void sub_14012c090(void *, void *, void *);
void f(void ***a) {
    void *next = a[0][1];
    sub_14012c090(a, a, next);
    sub_140175470(*a, 136);
}
