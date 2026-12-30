void *sub_14036fb10(void);
void *sub_1404a01a0(void *);
unsigned char sub_1406e8230(void *, void *);
void *sub_1401ba3b0(void);
void sub_140316230(void *);
void sub_14031aa30(void *ctx, void *arg) {
    void *root = sub_14036fb10();
    void *obj = sub_1404a01a0(*(void **)((char *)root + 0x20));
    if (sub_1406e8230(obj, arg))
        sub_140316230(sub_1401ba3b0());
}
