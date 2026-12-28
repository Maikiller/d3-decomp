extern char table[];
extern void sub_140c7439e(void *);
extern void sub_140175470(void *, __int64);
void * f(void **a, int flag) {
    a[0] = table;
    sub_140c7439e(a+1);
    if (flag & 1) sub_140175470(a, 24);
    return a;
}
