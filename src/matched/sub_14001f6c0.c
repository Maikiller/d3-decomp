typedef int (*F)(void*, int, int);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_141424100; extern unsigned char g_141424108;
int sub_14001f6c0(void* a, int b, int c){ if (g_14185e458 && !g_141424100 && !g_141424108) { g_141424100 = g_14185e458(0x6c1f3fe4); g_141424108 = 1; } if (!g_141424100) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_141424100; s.ctx = 0; g_14185e460 && g_14185e460(0x6c1f3fe4, &s.ctx); s.r = s.fn(a, b, c); g_14185e468 && g_14185e468(0x6c1f3fe4, s.ctx, s.r); return s.r; }
