typedef int (*F)(void*, int, int);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_141423038; extern unsigned char g_141423040;
int sub_140016120(void* a, int b, int c){ if (g_14185e458 && !g_141423038 && !g_141423040) { g_141423038 = g_14185e458(0xf5a0f22c); g_141423040 = 1; } if (!g_141423038) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_141423038; s.ctx = 0; g_14185e460 && g_14185e460(0xf5a0f22c, &s.ctx); s.r = s.fn(a, b, c); g_14185e468 && g_14185e468(0xf5a0f22c, s.ctx, s.r); return s.r; }
