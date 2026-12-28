typedef int (*F)(void*);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_141425798; extern unsigned char g_1414257a0;
int sub_14002bd00(void* a){ if (g_14185e458 && !g_141425798 && !g_1414257a0) { g_141425798 = g_14185e458(0x47bad137); g_1414257a0 = 1; } if (!g_141425798) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_141425798; s.ctx = 0; g_14185e460 && g_14185e460(0x47bad137, &s.ctx); s.r = s.fn(a); g_14185e468 && g_14185e468(0x47bad137, s.ctx, s.r); return s.r; }
