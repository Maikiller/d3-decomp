extern void *vt[];
void h(void*, void*);
struct B { void *v; B(); ~B(); };
struct S : B { S(void *x); };
S::S(void *x) { v = vt; h(this, x); }
