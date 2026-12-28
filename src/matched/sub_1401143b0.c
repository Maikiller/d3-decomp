extern char table[];
extern void sub_1401203f0(void *);
extern void sub_140114430(void *);
void f(void **a) {
    a[0] = table;
    sub_1401203f0(a+1);
    sub_140114430(a+6);
}
