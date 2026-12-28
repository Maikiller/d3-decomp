typedef int (*F)(void*);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_141422c60; extern unsigned char g_141422c68;
int sub_140013fb0(void* a){ if (g_14185e458 && !g_141422c60 && !g_141422c68) { g_141422c60 = g_14185e458(0x1053fa5); g_141422c68 = 1; } if (!g_141422c60) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_141422c60; s.ctx = 0; g_14185e460 && g_14185e460(0x1053fa5, &s.ctx); s.r = s.fn(a); g_14185e468 && g_14185e468(0x1053fa5, s.ctx, s.r); return s.r; }
