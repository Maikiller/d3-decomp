extern int sub_140b59d10(void *, int *, void *, void **);
int sub_140b5f2a0(int key, void *value, void *ctx, void *owner) {
    return sub_140b59d10(owner, &key, value, &ctx);
}
