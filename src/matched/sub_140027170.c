typedef int (*F)(void*);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_141424ee0; extern unsigned char g_141424ee8;
int sub_140027170(void* a){ if (g_14185e458 && !g_141424ee0 && !g_141424ee8) { g_141424ee0 = g_14185e458(0x6ba2a5d6); g_141424ee8 = 1; } if (!g_141424ee0) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_141424ee0; s.ctx = 0; g_14185e460 && g_14185e460(0x6ba2a5d6, &s.ctx); s.r = s.fn(a); g_14185e468 && g_14185e468(0x6ba2a5d6, s.ctx, s.r); return s.r; }
