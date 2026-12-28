typedef int (*F)(void*);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_141424238; extern unsigned char g_141424240;
int sub_1400201e0(void* a){ if (g_14185e458 && !g_141424238 && !g_141424240) { g_141424238 = g_14185e458(0x854ba405); g_141424240 = 1; } if (!g_141424238) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_141424238; s.ctx = 0; g_14185e460 && g_14185e460(0x854ba405, &s.ctx); s.r = s.fn(a); g_14185e468 && g_14185e468(0x854ba405, s.ctx, s.r); return s.r; }
