struct Src { void *x; };
struct B { B(void *, int); ~B(); };
extern "C" void sub_140bab7c0(void *, Src *);
struct A : B { A(Src *); };
A::A(Src *s) : B(s->x, 0) { sub_140bab7c0(this, s); }
