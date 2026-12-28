typedef int (*F)(void*);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_141424130; extern unsigned char g_141424138;
int sub_14001f850(void* a){ if (g_14185e458 && !g_141424130 && !g_141424138) { g_141424130 = g_14185e458(0xcda14d8a); g_141424138 = 1; } if (!g_141424130) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_141424130; s.ctx = 0; g_14185e460 && g_14185e460(0xcda14d8a, &s.ctx); s.r = s.fn(a); g_14185e468 && g_14185e468(0xcda14d8a, s.ctx, s.r); return s.r; }
