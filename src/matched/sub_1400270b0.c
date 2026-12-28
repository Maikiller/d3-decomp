typedef int (*F)(void*);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_141424ec8; extern unsigned char g_141424ed0;
int sub_1400270b0(void* a){ if (g_14185e458 && !g_141424ec8 && !g_141424ed0) { g_141424ec8 = g_14185e458(0xcde8e1a3); g_141424ed0 = 1; } if (!g_141424ec8) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_141424ec8; s.ctx = 0; g_14185e460 && g_14185e460(0xcde8e1a3, &s.ctx); s.r = s.fn(a); g_14185e468 && g_14185e468(0xcde8e1a3, s.ctx, s.r); return s.r; }
