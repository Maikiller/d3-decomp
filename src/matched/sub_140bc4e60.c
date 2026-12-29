extern unsigned char sub_140bc4dc0(void *, void *, void *, void *, int);
typedef void (*Notify)(void *, unsigned, int);
unsigned char sub_140bc4e60(void *a, void *b, void *c, void *d, int e, Notify *cb) {
    unsigned char v = sub_140bc4dc0(a, b, c, d, e);
    if (v == 6 || v == 7 || v == 3) goto accepted;
    (*cb)(cb, v, e);
    return 0;
accepted:
    return v;
}
