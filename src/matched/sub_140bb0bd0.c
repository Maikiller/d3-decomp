struct Src { void *x; };
struct B { B(void *); ~B(); };
extern "C" void sub_140bb1190(void *, Src *);
struct A : B { A(Src *); };
A::A(Src *s) : B(s->x) { sub_140bb1190(this, s); }
