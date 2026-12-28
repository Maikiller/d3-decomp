typedef int (*F)(void*);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_1414256f0; extern unsigned char g_1414256f8;
int sub_14002b760(void* a){ if (g_14185e458 && !g_1414256f0 && !g_1414256f8) { g_1414256f0 = g_14185e458(0xde1f9b45); g_1414256f8 = 1; } if (!g_1414256f0) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_1414256f0; s.ctx = 0; g_14185e460 && g_14185e460(0xde1f9b45, &s.ctx); s.r = s.fn(a); g_14185e468 && g_14185e468(0xde1f9b45, s.ctx, s.r); return s.r; }
