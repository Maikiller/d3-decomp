#pragma code_seg(".aux")
void Rel(void*);
struct P { void *obj; void *rc; __forceinline ~P() { if (rc) Rel(rc); } };
#pragma code_seg()
P Get(void*);
int M(void*, void*, void*, void*);
int f(void *s, void *a, void *b, void *c) { P p = Get(s); if (p.obj) return M(p.obj, a, b, c); return 0x3f4; }
