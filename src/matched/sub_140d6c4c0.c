extern const char g_1411be850[];
extern void *sub_140d732f0(void *, void *, const char *);
int sub_140d6c4c0(void **ctx, void *unused, void *name, void **out, int *len) {
    void *p = sub_140d732f0(*ctx, name, g_1411be850);
    if (!p) return 0x40;
    *out = p;
    *len = 0;
    return 0;
}
