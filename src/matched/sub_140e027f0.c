struct VT { void (*fn)(void *, void *, int); };
struct A { VT *mgr; char s[0x18]; ~A() { mgr->fn((char *)this + 0x8, 0, 0); } };
struct B { char d[0x30]; ~B() { sub_14095a2d0(); } void sub_14095a2d0(); };
struct C { char d[0x8]; ~C() { sub_1409356b0(); } void sub_1409356b0(); };
struct sub_140e027f0 { char pad[0x8]; A a; B b; C c; ~sub_140e027f0(); };
sub_140e027f0::~sub_140e027f0() {}
