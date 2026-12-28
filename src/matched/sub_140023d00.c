typedef int (*F)(void*);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_1414248f8; extern unsigned char g_141424900;
int sub_140023d00(void* a){ if (g_14185e458 && !g_1414248f8 && !g_141424900) { g_1414248f8 = g_14185e458(0x348ff8e1); g_141424900 = 1; } if (!g_1414248f8) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_1414248f8; s.ctx = 0; g_14185e460 && g_14185e460(0x348ff8e1, &s.ctx); s.r = s.fn(a); g_14185e468 && g_14185e468(0x348ff8e1, s.ctx, s.r); return s.r; }
