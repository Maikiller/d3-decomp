typedef int (*F)(void*, int, int);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_141424250; extern unsigned char g_141424258;
int sub_1400202a0(void* a, int b, int c){ if (g_14185e458 && !g_141424250 && !g_141424258) { g_141424250 = g_14185e458(0xe7cb998d); g_141424258 = 1; } if (!g_141424250) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_141424250; s.ctx = 0; g_14185e460 && g_14185e460(0xe7cb998d, &s.ctx); s.r = s.fn(a, b, c); g_14185e468 && g_14185e468(0xe7cb998d, s.ctx, s.r); return s.r; }
