typedef int (*F)(void*);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_141423128; extern unsigned char g_141423130;
int sub_1400169a0(void* a){ if (g_14185e458 && !g_141423128 && !g_141423130) { g_141423128 = g_14185e458(0xc8ff7258); g_141423130 = 1; } if (!g_141423128) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_141423128; s.ctx = 0; g_14185e460 && g_14185e460(0xc8ff7258, &s.ctx); s.r = s.fn(a); g_14185e468 && g_14185e468(0xc8ff7258, s.ctx, s.r); return s.r; }
