typedef int (*F)(void*);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_141424970; extern unsigned char g_141424978;
int sub_1400240e0(void* a){ if (g_14185e458 && !g_141424970 && !g_141424978) { g_141424970 = g_14185e458(0xf6a1ad68); g_141424978 = 1; } if (!g_141424970) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_141424970; s.ctx = 0; g_14185e460 && g_14185e460(0xf6a1ad68, &s.ctx); s.r = s.fn(a); g_14185e468 && g_14185e468(0xf6a1ad68, s.ctx, s.r); return s.r; }
