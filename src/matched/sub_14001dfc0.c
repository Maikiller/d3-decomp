typedef int (*F)(void *, unsigned char);
extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141423e60;
extern "C" unsigned char g_141423e68;
extern "C" int sub_14001dfc0(void *a, unsigned char b)
{
    if (g_14185e458 && !g_141423e60 && !g_141423e68) {
        g_141423e60 = g_14185e458(0xb23b70ee);
        g_141423e68 = 1;
    }
    if (!g_141423e60)
        return 0xfffffffd;
    struct { F f; void *ctx; int r; } s;
    s.f = (F)g_141423e60;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0xb23b70ee, &s.ctx);
    s.r = s.f(a, b);
    g_14185e468 && g_14185e468(0xb23b70ee, s.ctx, s.r);
    return s.r;
}
