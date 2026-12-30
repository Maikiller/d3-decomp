int sub_1405cd1a0(void *, void *);
void sub_1402df930(char *, void *);
void sub_1405cf680(void *ctx, void *key) {
    int index = sub_1405cd1a0(ctx, key);
    if (index != -1) {
        char *items = *(void * *)((char *)ctx + 0x1d48);
        sub_1402df930(items + (__int64)index * 0x2d0, key);
    }
}
