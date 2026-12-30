extern "C" void sub_14020b7b0(void *);
struct Cb { void (**fn)(void *, int, int); char payload[0x10]; ~Cb() { (*fn)(payload, 0, 0); } };
struct A { char d[8]; ~A() { sub_14020b7b0(this); } }; struct B : A { ~B() {} }; struct Member { B b; ~Member() {} };
struct sub_140636d90 { char pad[0x10]; Cb cb; Member m; ~sub_140636d90(); };
sub_140636d90::~sub_140636d90() {}
