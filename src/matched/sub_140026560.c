typedef int (*F)(void*, int, int);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_141424d78; extern unsigned char g_141424d80;
int sub_140026560(void* a, int b, int c){ if (g_14185e458 && !g_141424d78 && !g_141424d80) { g_141424d78 = g_14185e458(0x44ee4841); g_141424d80 = 1; } if (!g_141424d78) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_141424d78; s.ctx = 0; g_14185e460 && g_14185e460(0x44ee4841, &s.ctx); s.r = s.fn(a, b, c); g_14185e468 && g_14185e468(0x44ee4841, s.ctx, s.r); return s.r; }
