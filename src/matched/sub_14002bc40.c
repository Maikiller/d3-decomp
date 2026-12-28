typedef int (*F)(void*);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_141425780; extern unsigned char g_141425788;
int sub_14002bc40(void* a){ if (g_14185e458 && !g_141425780 && !g_141425788) { g_141425780 = g_14185e458(0x61041c24); g_141425788 = 1; } if (!g_141425780) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_141425780; s.ctx = 0; g_14185e460 && g_14185e460(0x61041c24, &s.ctx); s.r = s.fn(a); g_14185e468 && g_14185e468(0x61041c24, s.ctx, s.r); return s.r; }
