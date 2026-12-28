typedef int (*F)(void*);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_141423098; extern unsigned char g_1414230a0;
int sub_140016460(void* a){ if (g_14185e458 && !g_141423098 && !g_1414230a0) { g_141423098 = g_14185e458(0xa064bdfc); g_1414230a0 = 1; } if (!g_141423098) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_141423098; s.ctx = 0; g_14185e460 && g_14185e460(0xa064bdfc, &s.ctx); s.r = s.fn(a); g_14185e468 && g_14185e468(0xa064bdfc, s.ctx, s.r); return s.r; }
