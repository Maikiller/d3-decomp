extern void *g_1417c4068;
void sub_14087d1b0(void *, void *);
int sub_1404f17d0(void *ctx, void *out) {
    void *obj = *(void * *)((char *)ctx + 0x18);
    if (!obj) return 0;
    void *value = *(void * *)((char *)obj + 0x28);
    if (!value) value = *(void * *)((char *)g_1417c4068 + 0x28);
    sub_14087d1b0(out, value);
    return 1;
}
