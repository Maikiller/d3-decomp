typedef int (*F)(void*);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_141423140; extern unsigned char g_141423148;
int sub_140016a60(void* a){ if (g_14185e458 && !g_141423140 && !g_141423148) { g_141423140 = g_14185e458(0xe5a9aae0); g_141423148 = 1; } if (!g_141423140) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_141423140; s.ctx = 0; g_14185e460 && g_14185e460(0xe5a9aae0, &s.ctx); s.r = s.fn(a); g_14185e468 && g_14185e468(0xe5a9aae0, s.ctx, s.r); return s.r; }
