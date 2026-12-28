typedef int (*F)(void*);
extern void* (*g_14185e458)(unsigned); extern int (*g_14185e460)(unsigned, void**); extern int (*g_14185e468)(unsigned, void*, int);
extern void* g_141423500; extern unsigned char g_141423508;
int sub_140018b30(void* a){ if (g_14185e458 && !g_141423500 && !g_141423508) { g_141423500 = g_14185e458(0xb476bf61); g_141423508 = 1; } if (!g_141423500) return 0xfffffffd; struct { F fn; void* ctx; int r; } s; s.fn = (F)g_141423500; s.ctx = 0; g_14185e460 && g_14185e460(0xb476bf61, &s.ctx); s.r = s.fn(a); g_14185e468 && g_14185e468(0xb476bf61, s.ctx, s.r); return s.r; }
