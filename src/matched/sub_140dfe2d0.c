extern "C" char g_140fce128;
struct VT { void (*fn)(void *, void *, int); };
struct Func { void *a; VT *vt; char s[0x10];
    __forceinline Func(Func &o) { void (*f)(void *, void *, int) = o.vt->fn; f(s, o.s, 0x2); a = o.a; vt = o.vt; o.a = 0; o.vt = (VT *)&g_140fce128; }
    ~Func(); };
extern "C" void sub_140934b00(void *, const void *);
struct B { B(const B &o) { sub_140934b00(this, &o); } ~B(); char d[0x10]; };
struct X { Func f; B b; X(const B &, Func &); };
X::X(const B &bb, Func &ff) : f(ff), b(bb) {}
