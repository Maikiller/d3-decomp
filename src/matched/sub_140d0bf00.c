int sub_140d0c630(char *, unsigned char *, int, int, int *);
int sub_140d0bf00(char * p, unsigned short *out) {
    unsigned char value;
    int count;
    int result = sub_140d0c630(p, &value, 1, 1, &count);
    if (out) *out = value;
    return result;
}
