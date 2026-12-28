typedef int (*F)(void*);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_141422eb8; extern unsigned char g_141422ec0;
int sub_1400153e0(void* a){ if (g_14185e458 && !g_141422eb8 && !g_141422ec0) { g_141422eb8 = g_14185e458(0xd2ccf5d6); g_141422ec0 = 1; } if (!g_141422eb8) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_141422eb8; s.ctx = 0; g_14185e460 && g_14185e460(0xd2ccf5d6, &s.ctx); s.r = s.fn(a); g_14185e468 && g_14185e468(0xd2ccf5d6, s.ctx, s.r); return s.r; }
