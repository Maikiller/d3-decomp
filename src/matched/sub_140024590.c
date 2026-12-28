typedef int (*F)(void*);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_141424a00; extern unsigned char g_141424a08;
int sub_140024590(void* a){ if (g_14185e458 && !g_141424a00 && !g_141424a08) { g_141424a00 = g_14185e458(0xc9a8ecec); g_141424a08 = 1; } if (!g_141424a00) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_141424a00; s.ctx = 0; g_14185e460 && g_14185e460(0xc9a8ecec, &s.ctx); s.r = s.fn(a); g_14185e468 && g_14185e468(0xc9a8ecec, s.ctx, s.r); return s.r; }
