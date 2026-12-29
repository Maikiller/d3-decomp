extern char *g_1414150b0;
extern int sub_140c7ab00(void *, void *, int, void *, int, int);

int sub_140c7f480(void *p, int size, int flags, void *ctx) {
    return sub_140c7ab00(*(void **)(g_1414150b0 + 0xd8), p, size, ctx, 0, flags | 0x10);
}
