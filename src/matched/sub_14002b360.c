typedef int (*F)(void*);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_141425678; extern unsigned char g_141425680;
int sub_14002b360(void* a){ if (g_14185e458 && !g_141425678 && !g_141425680) { g_141425678 = g_14185e458(0x5927b094); g_141425680 = 1; } if (!g_141425678) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_141425678; s.ctx = 0; g_14185e460 && g_14185e460(0x5927b094, &s.ctx); s.r = s.fn(a); g_14185e468 && g_14185e468(0x5927b094, s.ctx, s.r); return s.r; }
