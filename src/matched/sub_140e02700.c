extern "C" void sub_1409356b0(void *), sub_14095a2d0(void *);
struct A { char d[0x48 - 0x20]; ~A() { sub_1409356b0(this); } };
struct C { char d[0x70 - 0x48]; ~C() { sub_1409356b0(this); } };
struct B { char d[0xa0 - 0x70]; ~B() { sub_14095a2d0(this); } };
struct D { char d[0x8]; ~D() { sub_1409356b0(this); } };
struct Callback { void (**dispatch)(void *, int, int); char data[0x10]; ~Callback() { (*dispatch)(data, 0, 0); } };
struct sub_140e02700 { void *header; Callback cb; A a; C c; B b; D e; ~sub_140e02700(); };
sub_140e02700::~sub_140e02700() {}
