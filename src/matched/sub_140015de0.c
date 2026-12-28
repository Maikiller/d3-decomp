typedef int (*F)(void*, int, int);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_141422fd8; extern unsigned char g_141422fe0;
int sub_140015de0(void* a, int b, int c){ if (g_14185e458 && !g_141422fd8 && !g_141422fe0) { g_141422fd8 = g_14185e458(0x172409b4); g_141422fe0 = 1; } if (!g_141422fd8) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_141422fd8; s.ctx = 0; g_14185e460 && g_14185e460(0x172409b4, &s.ctx); s.r = s.fn(a, b, c); g_14185e468 && g_14185e468(0x172409b4, s.ctx, s.r); return s.r; }
