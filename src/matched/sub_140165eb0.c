typedef void (*Callback)(void *, int);
extern int sub_140120230(void *);
void f(bool flag, void **a) {
    if (!flag && !sub_140120230((char *)a + 28) && a) ((Callback *)*a)[0](a, 1);
}
