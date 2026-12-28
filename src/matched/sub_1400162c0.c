typedef int (*F)(void*, int, int);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_141423068; extern unsigned char g_141423070;
int sub_1400162c0(void* a, int b, int c){ if (g_14185e458 && !g_141423068 && !g_141423070) { g_141423068 = g_14185e458(0x3fc9a59c); g_141423070 = 1; } if (!g_141423068) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_141423068; s.ctx = 0; g_14185e460 && g_14185e460(0x3fc9a59c, &s.ctx); s.r = s.fn(a, b, c); g_14185e468 && g_14185e468(0x3fc9a59c, s.ctx, s.r); return s.r; }
