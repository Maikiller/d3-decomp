#pragma code_seg(".aux")
void Rel(void*);
struct P { void *obj; void *rc; __forceinline ~P() { if (rc) Rel(rc); } };
#pragma code_seg()
P Get(void*);
void M(void*, int);
void f(void *s, int x) { P p = Get(s); if (p.obj) M(p.obj, x); }
