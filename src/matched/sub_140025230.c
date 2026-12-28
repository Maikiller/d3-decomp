typedef int (*F)(void*);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_141424b80; extern unsigned char g_141424b88;
int sub_140025230(void* a){ if (g_14185e458 && !g_141424b80 && !g_141424b88) { g_141424b80 = g_14185e458(0xb30cd1a7); g_141424b88 = 1; } if (!g_141424b80) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_141424b80; s.ctx = 0; g_14185e460 && g_14185e460(0xb30cd1a7, &s.ctx); s.r = s.fn(a); g_14185e468 && g_14185e468(0xb30cd1a7, s.ctx, s.r); return s.r; }
