typedef int (*F)(void*, int, int);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_141424670; extern unsigned char g_141424678;
int sub_140022700(void* a, int b, int c){ if (g_14185e458 && !g_141424670 && !g_141424678) { g_141424670 = g_14185e458(0x4d959a89); g_141424678 = 1; } if (!g_141424670) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_141424670; s.ctx = 0; g_14185e460 && g_14185e460(0x4d959a89, &s.ctx); s.r = s.fn(a, b, c); g_14185e468 && g_14185e468(0x4d959a89, s.ctx, s.r); return s.r; }
