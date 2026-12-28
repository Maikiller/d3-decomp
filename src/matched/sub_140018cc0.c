typedef int (*F)(void*);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_141423530; extern unsigned char g_141423538;
int sub_140018cc0(void* a){ if (g_14185e458 && !g_141423530 && !g_141423538) { g_141423530 = g_14185e458(0x3111bed1); g_141423538 = 1; } if (!g_141423530) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_141423530; s.ctx = 0; g_14185e460 && g_14185e460(0x3111bed1, &s.ctx); s.r = s.fn(a); g_14185e468 && g_14185e468(0x3111bed1, s.ctx, s.r); return s.r; }
