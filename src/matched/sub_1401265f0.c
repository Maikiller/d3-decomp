extern int (*closeHandle)(__int64);
void f(__int64 a) {
    if (a != -1) closeHandle(a);
}
