typedef int (*F)(void*);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_141424958; extern unsigned char g_141424960;
int sub_140024020(void* a){ if (g_14185e458 && !g_141424958 && !g_141424960) { g_141424958 = g_14185e458(0x3a153134); g_141424960 = 1; } if (!g_141424958) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_141424958; s.ctx = 0; g_14185e460 && g_14185e460(0x3a153134, &s.ctx); s.r = s.fn(a); g_14185e468 && g_14185e468(0x3a153134, s.ctx, s.r); return s.r; }
