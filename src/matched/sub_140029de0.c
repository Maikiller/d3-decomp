typedef int (*F)(void*);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_141425408; extern unsigned char g_141425410;
int sub_140029de0(void* a){ if (g_14185e458 && !g_141425408 && !g_141425410) { g_141425408 = g_14185e458(0xfcbc7e14); g_141425410 = 1; } if (!g_141425408) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_141425408; s.ctx = 0; g_14185e460 && g_14185e460(0xfcbc7e14, &s.ctx); s.r = s.fn(a); g_14185e468 && g_14185e468(0xfcbc7e14, s.ctx, s.r); return s.r; }
