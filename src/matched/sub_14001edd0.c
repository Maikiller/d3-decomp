typedef int (*F)(void*);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_141423ff8; extern unsigned char g_141424000;
int sub_14001edd0(void* a){ if (g_14185e458 && !g_141423ff8 && !g_141424000) { g_141423ff8 = g_14185e458(0x15658be6); g_141424000 = 1; } if (!g_141423ff8) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_141423ff8; s.ctx = 0; g_14185e460 && g_14185e460(0x15658be6, &s.ctx); s.r = s.fn(a); g_14185e468 && g_14185e468(0x15658be6, s.ctx, s.r); return s.r; }
