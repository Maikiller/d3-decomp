struct Src { void *x; };
struct B { B(void *, int); ~B(); };
extern "C" void sub_140b8d630(void *, Src *);
struct A : B { A(Src *); };
A::A(Src *s) : B(s->x, 0) { sub_140b8d630(this, s); }
