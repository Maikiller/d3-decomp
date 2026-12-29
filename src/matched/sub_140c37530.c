extern void *(*g_141414858)(int, int);
int sub_140c37530(void *ctx, void **out) {
    *out = g_141414858(1, 0x10);
    int err = 0x1b;
    if (*out) err = 0;
    return err;
}
