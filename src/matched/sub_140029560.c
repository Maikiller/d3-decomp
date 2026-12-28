typedef int (*F)(void*, int, int);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_141425300; extern unsigned char g_141425308;
int sub_140029560(void* a, int b, int c){ if (g_14185e458 && !g_141425300 && !g_141425308) { g_141425300 = g_14185e458(0x9de8c729); g_141425308 = 1; } if (!g_141425300) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_141425300; s.ctx = 0; g_14185e460 && g_14185e460(0x9de8c729, &s.ctx); s.r = s.fn(a, b, c); g_14185e468 && g_14185e468(0x9de8c729, s.ctx, s.r); return s.r; }
