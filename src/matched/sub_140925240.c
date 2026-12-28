#pragma code_seg(".aux")
void Rel(void*);
struct P { void *obj; void *rc; __forceinline ~P() { if (rc) Rel(rc); } };
#pragma code_seg()
P Get(void*);
bool M(void*, void*, void*);
bool f(void *s, void *a, void *b) { P p = Get(s); if (p.obj) return M(p.obj, a, b); return false; }
