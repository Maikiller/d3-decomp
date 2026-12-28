typedef int (*F)(void*);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_141422df8; extern unsigned char g_141422e00;
int sub_140014d70(void* a){ if (g_14185e458 && !g_141422df8 && !g_141422e00) { g_141422df8 = g_14185e458(0x2863148d); g_141422e00 = 1; } if (!g_141422df8) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_141422df8; s.ctx = 0; g_14185e460 && g_14185e460(0x2863148d, &s.ctx); s.r = s.fn(a); g_14185e468 && g_14185e468(0x2863148d, s.ctx, s.r); return s.r; }
