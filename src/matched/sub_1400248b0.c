typedef int (*F)(void*);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_141424a60; extern unsigned char g_141424a68;
int sub_1400248b0(void* a){ if (g_14185e458 && !g_141424a60 && !g_141424a68) { g_141424a60 = g_14185e458(0xa17daabe); g_141424a68 = 1; } if (!g_141424a60) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_141424a60; s.ctx = 0; g_14185e460 && g_14185e460(0xa17daabe, &s.ctx); s.r = s.fn(a); g_14185e468 && g_14185e468(0xa17daabe, s.ctx, s.r); return s.r; }
