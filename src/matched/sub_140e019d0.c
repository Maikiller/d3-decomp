extern "C" { void sub_14095a2d0(void *); void sub_140ee4b10(void *); }
struct Mgr { void (*f)(void *, void *, int); };
struct F { Mgr *m; char buf[0x10]; ~F() { m->f(buf, 0, 0); } };
struct B { char d[0x28]; ~B() { sub_140ee4b10(this); } };
struct C { char d[0x8]; ~C() { sub_14095a2d0(this); } };
struct In { char h[0x8]; F f; B b; C c; };
struct sub_140e019d0 { char h[0x8]; In in; ~sub_140e019d0(); };
sub_140e019d0::~sub_140e019d0() {}
