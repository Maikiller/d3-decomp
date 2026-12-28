typedef int (*F)(void*);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_1414243e8; extern unsigned char g_1414243f0;
int sub_1400210a0(void* a){ if (g_14185e458 && !g_1414243e8 && !g_1414243f0) { g_1414243e8 = g_14185e458(0xe23b68c1); g_1414243f0 = 1; } if (!g_1414243e8) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_1414243e8; s.ctx = 0; g_14185e460 && g_14185e460(0xe23b68c1, &s.ctx); s.r = s.fn(a); g_14185e468 && g_14185e468(0xe23b68c1, s.ctx, s.r); return s.r; }
