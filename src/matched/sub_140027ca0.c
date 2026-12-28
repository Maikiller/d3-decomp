typedef int (*F)(void*);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_141425030; extern unsigned char g_141425038;
int sub_140027ca0(void* a){ if (g_14185e458 && !g_141425030 && !g_141425038) { g_141425030 = g_14185e458(0x583113ed); g_141425038 = 1; } if (!g_141425030) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_141425030; s.ctx = 0; g_14185e460 && g_14185e460(0x583113ed, &s.ctx); s.r = s.fn(a); g_14185e468 && g_14185e468(0x583113ed, s.ctx, s.r); return s.r; }
