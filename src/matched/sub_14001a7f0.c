typedef int (*F)(void*);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_141423830; extern unsigned char g_141423838;
int sub_14001a7f0(void* a){ if (g_14185e458 && !g_141423830 && !g_141423838) { g_141423830 = g_14185e458(0xe9c5853); g_141423838 = 1; } if (!g_141423830) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_141423830; s.ctx = 0; g_14185e460 && g_14185e460(0xe9c5853, &s.ctx); s.r = s.fn(a); g_14185e468 && g_14185e468(0xe9c5853, s.ctx, s.r); return s.r; }
