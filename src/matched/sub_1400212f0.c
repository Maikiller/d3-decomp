typedef int (*F)(void*);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_141424430; extern unsigned char g_141424438;
int sub_1400212f0(void* a){ if (g_14185e458 && !g_141424430 && !g_141424438) { g_141424430 = g_14185e458(0x69a9874d); g_141424438 = 1; } if (!g_141424430) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_141424430; s.ctx = 0; g_14185e460 && g_14185e460(0x69a9874d, &s.ctx); s.r = s.fn(a); g_14185e468 && g_14185e468(0x69a9874d, s.ctx, s.r); return s.r; }
