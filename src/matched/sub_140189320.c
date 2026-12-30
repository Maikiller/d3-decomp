void sub_1401895e0(void *, void *, void *, void *, void *, int);
void **sub_140189320(void **obj, void *a, void *b, void *c, void *d, void *e, void *f, int flags) {
    sub_1401895e0(obj, a, b, c, d, flags | 0x11);
    obj[4] = e;
    obj[5] = f;
    return obj;
}
