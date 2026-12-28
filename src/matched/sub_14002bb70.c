extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141425768;
extern "C" unsigned char g_141425770;
typedef int (*Fn)(int a, void *b, void *c);
extern "C" int sub_14002bb70(int a, void *b, void *c)
{
    if (g_14185e458 && !g_141425768 && !g_141425770) {
        g_141425768 = g_14185e458(0x6a9f5b63);
        g_141425770 = 1;
    }
    if (!g_141425768)
        return 0xfffffffd;
    struct { Fn f; void *ctx; int r; } s;
    s.f = (Fn)g_141425768;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0x6a9f5b63, &s.ctx);
    s.r = s.f(a, b, c);
    g_14185e468 && g_14185e468(0x6a9f5b63, s.ctx, s.r);
    return s.r;
}
