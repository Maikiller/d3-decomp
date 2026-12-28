typedef int (*F)(void*);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_141424118; extern unsigned char g_141424120;
int sub_14001f790(void* a){ if (g_14185e458 && !g_141424118 && !g_141424120) { g_141424118 = g_14185e458(0x53dabbca); g_141424120 = 1; } if (!g_141424118) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_141424118; s.ctx = 0; g_14185e460 && g_14185e460(0x53dabbca, &s.ctx); s.r = s.fn(a); g_14185e468 && g_14185e468(0x53dabbca, s.ctx, s.r); return s.r; }
