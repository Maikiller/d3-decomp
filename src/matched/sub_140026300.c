typedef int (*F)(void*);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_141424d30; extern unsigned char g_141424d38;
int sub_140026300(void* a){ if (g_14185e458 && !g_141424d30 && !g_141424d38) { g_141424d30 = g_14185e458(0x44f0ecd1); g_141424d38 = 1; } if (!g_141424d30) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_141424d30; s.ctx = 0; g_14185e460 && g_14185e460(0x44f0ecd1, &s.ctx); s.r = s.fn(a); g_14185e468 && g_14185e468(0x44f0ecd1, s.ctx, s.r); return s.r; }
