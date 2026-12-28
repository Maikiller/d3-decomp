struct P { virtual void v0(); virtual void v1(); virtual void v2(); };
struct O { char pad[0x10]; P* a; P* b; };
void F(O*, int);
static __forceinline void Rel(P*& p){ if (p) p->v2(); p = 0; }
void f(void*, O* o){ Rel(o->b); Rel(o->a); F(o, 0); }
