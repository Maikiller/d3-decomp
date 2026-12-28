extern void sub_140116770(void *);
void f(void **a) {
    *(int *)a = 0;
    sub_140116770((char *)a + 4);
    a[12] = 0;
}
