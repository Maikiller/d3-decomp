typedef int (*F)(void*);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_141425348; extern unsigned char g_141425350;
int sub_1400297b0(void* a){ if (g_14185e458 && !g_141425348 && !g_141425350) { g_141425348 = g_14185e458(0xc9d86e33); g_141425350 = 1; } if (!g_141425348) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_141425348; s.ctx = 0; g_14185e460 && g_14185e460(0xc9d86e33, &s.ctx); s.r = s.fn(a); g_14185e468 && g_14185e468(0xc9d86e33, s.ctx, s.r); return s.r; }
