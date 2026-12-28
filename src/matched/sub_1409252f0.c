#pragma code_seg(".aux")
void Rel(void*);
struct P { void *obj; void *rc; __forceinline ~P() { if (rc) Rel(rc); } };
#pragma code_seg()
struct O { virtual void v0(); virtual bool v1(); };
P Get(void*);
bool f(void *s) { P p = Get(s); if (p.obj) return ((O*)p.obj)->v1(); return false; }
