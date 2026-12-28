typedef int (*F)(void*);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_141424eb0; extern unsigned char g_141424eb8;
int sub_140026ff0(void* a){ if (g_14185e458 && !g_141424eb0 && !g_141424eb8) { g_141424eb0 = g_14185e458(0x96bd040e); g_141424eb8 = 1; } if (!g_141424eb0) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_141424eb0; s.ctx = 0; g_14185e460 && g_14185e460(0x96bd040e, &s.ctx); s.r = s.fn(a); g_14185e468 && g_14185e468(0x96bd040e, s.ctx, s.r); return s.r; }
