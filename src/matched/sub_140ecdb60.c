extern void *sub_140ecdac0(void *, void *);
extern void sub_140e28ea0(void *, void **, void *);
unsigned char sub_140ecdb60(void *p, void *q, void *r) {
    void *out[4];
    void *obj = sub_140ecdac0(p, q);
    if (obj) {
        sub_140e28ea0(obj, out, r);
        return out[0] != 0;
    }
    return 0;
}
