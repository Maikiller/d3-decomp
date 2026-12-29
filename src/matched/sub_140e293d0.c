extern "C" void sub_140c15950(void *);
struct sub_1406e8020 { char d[8]; ~sub_1406e8020(); };
struct X { sub_1406e8020 t; };
struct Base { void *h; X x; __forceinline ~Base() { sub_140c15950((char *)this + 0x28); } }; struct T { Base b; };
struct sub_140e293d0 { void *table; T pair; ~sub_140e293d0(); };
sub_140e293d0::~sub_140e293d0() {}
