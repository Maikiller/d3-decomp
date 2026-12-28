extern void sub_140120230(void *);
void f(void **a) {
    sub_140120230(*a);
    *(int *)(a+1) = 17;
}
