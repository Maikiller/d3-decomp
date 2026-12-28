typedef int (*F)(void*);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_141422e10; extern unsigned char g_141422e18;
int sub_140014e30(void* a){ if (g_14185e458 && !g_141422e10 && !g_141422e18) { g_141422e10 = g_14185e458(0xab163097); g_141422e18 = 1; } if (!g_141422e10) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_141422e10; s.ctx = 0; g_14185e460 && g_14185e460(0xab163097, &s.ctx); s.r = s.fn(a); g_14185e468 && g_14185e468(0xab163097, s.ctx, s.r); return s.r; }
