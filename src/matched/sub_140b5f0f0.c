extern int sub_140b59660(void *, int *, void *, void **);
int sub_140b5f0f0(int key, void *value, void *ctx, void *owner) {
    return sub_140b59660(owner, &key, value, &ctx);
}
