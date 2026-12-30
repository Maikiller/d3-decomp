int sub_140d0c630(void *, short *, int, int, int *);
int sub_140d0c290(void *p, int *out) {
    short value;
    int count;
    int result = sub_140d0c630(p, &value, 2, 1, &count);
    if (out) *out = value;
    return result;
}
