typedef int (*F)(void*);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_141424700; extern unsigned char g_141424708;
int sub_140022c10(void* a){ if (g_14185e458 && !g_141424700 && !g_141424708) { g_141424700 = g_14185e458(0x410b5c25); g_141424708 = 1; } if (!g_141424700) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_141424700; s.ctx = 0; g_14185e460 && g_14185e460(0x410b5c25, &s.ctx); s.r = s.fn(a); g_14185e468 && g_14185e468(0x410b5c25, s.ctx, s.r); return s.r; }
