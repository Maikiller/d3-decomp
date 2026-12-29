extern "C" void sub_14095a2d0(void *), sub_140f17fb0(void *);
struct A { char d[0x28]; ~A() { sub_140f17fb0(this); } };
struct B { char d[0x8]; ~B() { sub_14095a2d0(this); } };
struct Callback { void (**dispatch)(void *, int, int); char data[0x10]; ~Callback() { (*dispatch)(data, 0, 0); } };
struct sub_140e02a20 { void *header; Callback cb; A a; B b; ~sub_140e02a20(); };
sub_140e02a20::~sub_140e02a20() {}
