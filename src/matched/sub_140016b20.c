typedef int (*F)(void*);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_141423158; extern unsigned char g_141423160;
int sub_140016b20(void* a){ if (g_14185e458 && !g_141423158 && !g_141423160) { g_141423158 = g_14185e458(0x2ac084fa); g_141423160 = 1; } if (!g_141423158) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_141423158; s.ctx = 0; g_14185e460 && g_14185e460(0x2ac084fa, &s.ctx); s.r = s.fn(a); g_14185e468 && g_14185e468(0x2ac084fa, s.ctx, s.r); return s.r; }
