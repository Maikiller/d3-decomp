typedef int (*F)(void*, int, int);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_1414242b0; extern unsigned char g_1414242b8;
int sub_1400205f0(void* a, int b, int c){ if (g_14185e458 && !g_1414242b0 && !g_1414242b8) { g_1414242b0 = g_14185e458(0xf98854c8); g_1414242b8 = 1; } if (!g_1414242b0) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_1414242b0; s.ctx = 0; g_14185e460 && g_14185e460(0xf98854c8, &s.ctx); s.r = s.fn(a, b, c); g_14185e468 && g_14185e468(0xf98854c8, s.ctx, s.r); return s.r; }
