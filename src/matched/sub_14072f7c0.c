void sub_140730440(void *, void **, int *, int);
int sub_14072f7c0(void *p, int n) {
    int count = 0;
    void *tmp = 0;
    sub_140730440(p, &tmp, &count, n);
    return count;
}
