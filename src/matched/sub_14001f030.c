typedef int (*F)(void*);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_141424040; extern unsigned char g_141424048;
int sub_14001f030(void* a){ if (g_14185e458 && !g_141424040 && !g_141424048) { g_141424040 = g_14185e458(0x8a50f126); g_141424048 = 1; } if (!g_141424040) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_141424040; s.ctx = 0; g_14185e460 && g_14185e460(0x8a50f126, &s.ctx); s.r = s.fn(a); g_14185e468 && g_14185e468(0x8a50f126, s.ctx, s.r); return s.r; }
