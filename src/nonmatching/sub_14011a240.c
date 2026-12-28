extern void sub_140175470(void *, __int64);
extern void sub_140119b70(void *, void *, void *);
void f(void ***a) {
    sub_140119b70(a, a, (*a)[1]);
    sub_140175470(*a, 72);
}
