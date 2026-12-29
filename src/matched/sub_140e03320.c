extern "C" void sub_1409356b0(void *), sub_1409356b0(void *);
struct A { char d[0x28]; ~A() { sub_1409356b0(this); } };
struct B { char d[0x8]; ~B() { sub_1409356b0(this); } };
struct Callback { void (**dispatch)(void *, int, int); char data[0x10]; ~Callback() { (*dispatch)(data, 0, 0); } };
struct sub_140e03320 { void *header; Callback cb; A a; B b; ~sub_140e03320(); };
sub_140e03320::~sub_140e03320() {}
