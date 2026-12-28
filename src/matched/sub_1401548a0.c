extern void * sub_140175b80(void *);
extern void sub_1401548e0(void *, void *);
void f(__int64 *a, void *b) {
    *(int *)(a+4) = *(int *)(a+1);
    __int64 t;
    a[3] = *(__int64 *)sub_140175b80(&t);
    sub_1401548e0(a, b);
}
