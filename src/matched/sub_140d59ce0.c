typedef void (*Run)(void *, void *, int, void *, int);
int sub_140d59ce0(void *unused, char *p, void *x, void *ctx, int a, int b)
{
    char *data = *(char **)(p + 0x28);
    void *obj = *(void **)(data + 8);
    (*(Run **)obj)[11](obj, x, a, ctx, b);
    return 0;
}
