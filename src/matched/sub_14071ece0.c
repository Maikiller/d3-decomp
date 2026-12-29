extern "C" char g_141089638[];
extern "C" void sub_14072cc40(void *);
extern "C" void sub_14071ec60(void *);
extern "C" void sub_14071ec70(void *);
extern "C" void sub_14056ae80(void *);
extern "C" void sub_140af6cf0(void *);
struct A { char d[0x28]; ~A() { sub_140af6cf0(this); } };
struct X { char d[0x28]; ~X() { sub_14071ec70(this); } };
struct B1 { char d[0x20]; ~B1() { sub_14056ae80(this); } };
struct B2 { char d[0x28]; ~B2() { sub_14056ae80(this); } };
struct C1 { char d[0x18]; ~C1() { sub_14071ec60(this); } };
struct C2 { char d[0x30]; ~C2() { sub_14071ec60(this); } };
struct C3 { char d[8]; ~C3() { sub_14071ec60(this); } };
struct sub_140af5fe0 { void *vt; ~sub_140af5fe0(); };
struct M : sub_140af5fe0 { A a; X x; B1 b1; B2 b2; C1 c1; C2 c2; C3 c3; ~M(); };
M::~M() {
    vt = g_141089638;
    sub_14072cc40(this);
}
