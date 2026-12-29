extern "C" void *(*g_141414858)(unsigned __int64, unsigned __int64);
extern "C" void (*g_141414840)(void *);
extern "C" void sub_140c61560(void *, void *, int);
extern "C" int sub_140c42590(void **, void *, void *);
extern "C" char g_141414c60[];
extern "C" int sub_140c60ce0(void **out, void *a, void *b, void *conn, int x) {
    void *cf = 0;
    int result;
    void *ctx = g_141414858(0x180, 1);
    if (!ctx) {
        result = 0x1b;
        goto done;
    }
    sub_140c61560(ctx, conn, x);
    result = sub_140c42590(&cf, g_141414c60, ctx);
done:
    *out = result == 0 ? cf : 0;
    if (result) {
        g_141414840(cf);
        cf = 0;
        g_141414840(ctx);
    }
    return result;
}
