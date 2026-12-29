extern int sub_140ca1c30(void *, void *, float);
static __inline int bad(float f) { return (*(unsigned *)&f & 0x7f800000) == 0x7f800000; }
int sub_140c86620(void **x, void *b, float v) {
    void *obj;
    int r;
    volatile float f = v; if ((*(unsigned *)&f & 0x7f800000) == 0x7f800000)
        return 0x1d;
    r = (*(int (**)(void *, unsigned, void **))((char *)*x + 0x120))(x, 0xfffffffe, &obj);
    if (!r) {
        r = sub_140ca1c30(obj, b, v);
        if (!r)
            r = (*(int (**)(void *))((char *)*x + 0x208))(x);
    }
    return r;
}
