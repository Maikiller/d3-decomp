typedef int (*F)(void*);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_1414253c0; extern unsigned char g_1414253c8;
int sub_140029ba0(void* a){ if (g_14185e458 && !g_1414253c0 && !g_1414253c8) { g_1414253c0 = g_14185e458(0x694d52e); g_1414253c8 = 1; } if (!g_1414253c0) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_1414253c0; s.ctx = 0; g_14185e460 && g_14185e460(0x694d52e, &s.ctx); s.r = s.fn(a); g_14185e468 && g_14185e468(0x694d52e, s.ctx, s.r); return s.r; }
