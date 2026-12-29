extern "C" char g_1410cb5d8[];
extern "C" void sub_140874460(void *);
extern "C" void sub_14071ec60(void *);
extern "C" void sub_14056ae80(void *);
extern "C" void sub_140af6cf0(void *);
struct A { char d[0x10]; ~A() { sub_140af6cf0(this); } };
struct B { char d[0x18]; ~B() { sub_14056ae80(this); } };
struct C { char d[0x10]; ~C() { sub_14071ec60(this); } };
struct sub_140af5fe0 { void *vt; ~sub_140af5fe0(); };
struct M : sub_140af5fe0 { A a; B b1; B b2; C c1; C c2; ~M(); };
M::~M() {
    vt = g_1410cb5d8;
    sub_140874460(this);
}
