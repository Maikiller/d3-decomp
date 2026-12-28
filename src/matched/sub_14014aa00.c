extern unsigned sub_140150c20(void *, int);
unsigned __int64 f(void **a) {
    unsigned __int64 high = sub_140150c20(a, 2);
    return (high << 32) | sub_140150c20(a, 1);
}
