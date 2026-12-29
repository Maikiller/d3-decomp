extern char *sub_1405db520(void);
extern void *sub_140608970(void *);
extern void sub_140e05fe0(void *,void *,void *);
void sub_140660140(void *p, void *q) {
    char *owner = sub_1405db520();
    void *object = sub_140608970(*(void **)(owner + 0x430));
    sub_140e05fe0(object, q, 0);
}
