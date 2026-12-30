int sub_140d0c630(char *, int *, int, int, int *);
int sub_140d0bfc0(char * p, int *out) {
    int value, count;
    int result = sub_140d0c630(p, &value, 4, 1, &count);
    if (out) *out = value;
    return result;
}
