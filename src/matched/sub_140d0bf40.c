extern int sub_140d0c630(void *, signed char *, int, int, void **);
int sub_140d0bf40(void *p, int *out) {
    signed char value;
    void *info;
    int result = sub_140d0c630(p, &value, 1, 1, &info);
    if (out) *out = value;
    return result;
}
