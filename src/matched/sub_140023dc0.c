typedef int (*F)(void*);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_141424910; extern unsigned char g_141424918;
int sub_140023dc0(void* a){ if (g_14185e458 && !g_141424910 && !g_141424918) { g_141424910 = g_14185e458(0xdfc063b7); g_141424918 = 1; } if (!g_141424910) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_141424910; s.ctx = 0; g_14185e460 && g_14185e460(0xdfc063b7, &s.ctx); s.r = s.fn(a); g_14185e468 && g_14185e468(0xdfc063b7, s.ctx, s.r); return s.r; }
