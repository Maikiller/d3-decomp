typedef int (*F)(void*, int, int);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_141423e48; extern unsigned char g_141423e50;
int sub_14001def0(void* a, int b, int c){ if (g_14185e458 && !g_141423e48 && !g_141423e50) { g_141423e48 = g_14185e458(0xfdfc7d49); g_141423e50 = 1; } if (!g_141423e48) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_141423e48; s.ctx = 0; g_14185e460 && g_14185e460(0xfdfc7d49, &s.ctx); s.r = s.fn(a, b, c); g_14185e468 && g_14185e468(0xfdfc7d49, s.ctx, s.r); return s.r; }
