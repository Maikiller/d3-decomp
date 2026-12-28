typedef int (*F)(void*, int, int);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_141424268; extern unsigned char g_141424270;
int sub_140020370(void* a, int b, int c){ if (g_14185e458 && !g_141424268 && !g_141424270) { g_141424268 = g_14185e458(0xa9062c78); g_141424270 = 1; } if (!g_141424268) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_141424268; s.ctx = 0; g_14185e460 && g_14185e460(0xa9062c78, &s.ctx); s.r = s.fn(a, b, c); g_14185e468 && g_14185e468(0xa9062c78, s.ctx, s.r); return s.r; }
