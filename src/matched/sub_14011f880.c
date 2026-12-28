extern char data[], callback[];
extern void sub_1401209a0(void *);
extern void sub_1401208a0(void *, void *);
void * f(void **a) {
    *a = data;
    sub_1401209a0(data);
    sub_1401208a0(*a, callback);
    return a;
}
