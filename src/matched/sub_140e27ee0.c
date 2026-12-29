struct VT { void (*fn)(void *, void *, int); };
struct A { VT *mgr; char s[0x10]; ~A() { mgr->fn((char *)this + 0x8, 0, 0); } };
struct B { char d[0x8]; ~B() { sub_1409a84b0(); } void sub_1409a84b0(); };
struct Inner { char pad[0x10]; A a; B b; };
struct sub_140e27ee0 { char pad[0x8]; Inner inner; ~sub_140e27ee0(); };
sub_140e27ee0::~sub_140e27ee0() {}
