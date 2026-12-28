typedef int (*F)(void*);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_141424610; extern unsigned char g_141424618;
int sub_140022360(void* a){ if (g_14185e458 && !g_141424610 && !g_141424618) { g_141424610 = g_14185e458(0xd58026b9); g_141424618 = 1; } if (!g_141424610) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_141424610; s.ctx = 0; g_14185e460 && g_14185e460(0xd58026b9, &s.ctx); s.r = s.fn(a); g_14185e468 && g_14185e468(0xd58026b9, s.ctx, s.r); return s.r; }
