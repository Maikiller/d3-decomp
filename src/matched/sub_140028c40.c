typedef int (*F)(void*);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_1414251f8; extern unsigned char g_141425200;
int sub_140028c40(void* a){ if (g_14185e458 && !g_1414251f8 && !g_141425200) { g_1414251f8 = g_14185e458(0xfa6a0675); g_141425200 = 1; } if (!g_1414251f8) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_1414251f8; s.ctx = 0; g_14185e460 && g_14185e460(0xfa6a0675, &s.ctx); s.r = s.fn(a); g_14185e468 && g_14185e468(0xfa6a0675, s.ctx, s.r); return s.r; }
