typedef int (*F)(void*);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_141423740; extern unsigned char g_141423748;
int sub_140019fa0(void* a){ if (g_14185e458 && !g_141423740 && !g_141423748) { g_141423740 = g_14185e458(0xbd3eb475); g_141423748 = 1; } if (!g_141423740) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_141423740; s.ctx = 0; g_14185e460 && g_14185e460(0xbd3eb475, &s.ctx); s.r = s.fn(a); g_14185e468 && g_14185e468(0xbd3eb475, s.ctx, s.r); return s.r; }
