extern int sub_140d0c630(void *, unsigned char *, int, int, int *);
int sub_140d0bf80(void *p, int *out) {
    int count;
    unsigned char value;
    int result = sub_140d0c630(p, &value, 1, 1, &count);
    if (out) *out = value;
    return result;
}
