typedef int (*F)(void*);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_141424f28; extern unsigned char g_141424f30;
int sub_1400273e0(void* a){ if (g_14185e458 && !g_141424f28 && !g_141424f30) { g_141424f28 = g_14185e458(0x869534e2); g_141424f30 = 1; } if (!g_141424f28) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_141424f28; s.ctx = 0; g_14185e460 && g_14185e460(0x869534e2, &s.ctx); s.r = s.fn(a); g_14185e468 && g_14185e468(0x869534e2, s.ctx, s.r); return s.r; }
