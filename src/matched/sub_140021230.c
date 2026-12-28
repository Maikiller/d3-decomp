typedef int (*F)(void*);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_141424418; extern unsigned char g_141424420;
int sub_140021230(void* a){ if (g_14185e458 && !g_141424418 && !g_141424420) { g_141424418 = g_14185e458(0xf4c863ac); g_141424420 = 1; } if (!g_141424418) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_141424418; s.ctx = 0; g_14185e460 && g_14185e460(0xf4c863ac, &s.ctx); s.r = s.fn(a); g_14185e468 && g_14185e468(0xf4c863ac, s.ctx, s.r); return s.r; }
