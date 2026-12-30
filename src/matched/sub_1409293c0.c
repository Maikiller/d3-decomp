int sub_140929400(void *, void *);
int sub_140928e60(void *, void *);
int sub_1409293c0(void *ctx, void *arg, int *out) {
    *out = *(void * *)((char *)ctx + 0x70) ? sub_140929400(ctx, arg) : sub_140928e60(ctx, arg);
    void *obj = *(void * *)((char *)ctx + 0x80);
    return (*(int (***)(void *))obj)[8](obj);
}
