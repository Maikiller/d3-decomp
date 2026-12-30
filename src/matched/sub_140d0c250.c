int sub_140d0c630(void *, unsigned short *, int, int, int *);
int sub_140d0c250(void *ctx, unsigned short *out) {
    unsigned short value;
    int count;
    int result = sub_140d0c630(ctx, &value, 2, 1, &count);
    if (out) *out = value;
    return result;
}
