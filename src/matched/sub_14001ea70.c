typedef int (*F)(void*, int, int);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_141423f98; extern unsigned char g_141423fa0;
int sub_14001ea70(void* a, int b, int c){ if (g_14185e458 && !g_141423f98 && !g_141423fa0) { g_141423f98 = g_14185e458(0xaed02700); g_141423fa0 = 1; } if (!g_141423f98) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_141423f98; s.ctx = 0; g_14185e460 && g_14185e460(0xaed02700, &s.ctx); s.r = s.fn(a, b, c); g_14185e468 && g_14185e468(0xaed02700, s.ctx, s.r); return s.r; }
