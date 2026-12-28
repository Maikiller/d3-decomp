extern int sub_1401619f0(void *, void *);
bool f(void *a, int *b) {
    int n = *b;
    if (sub_1401619f0(a, &n)) return false;
    *b = n;
    return true;
}
