typedef int (*F)(void*);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_141425318; extern unsigned char g_141425320;
int sub_140029630(void* a){ if (g_14185e458 && !g_141425318 && !g_141425320) { g_141425318 = g_14185e458(0xcb7c208d); g_141425320 = 1; } if (!g_141425318) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_141425318; s.ctx = 0; g_14185e460 && g_14185e460(0xcb7c208d, &s.ctx); s.r = s.fn(a); g_14185e468 && g_14185e468(0xcb7c208d, s.ctx, s.r); return s.r; }
