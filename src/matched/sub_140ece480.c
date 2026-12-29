extern "C" void sub_1409356b0(void *);
struct sub_1409353b0 { char d[0x20]; ~sub_1409353b0(); };
struct Inner : sub_1409353b0 { __forceinline ~Inner() { sub_1409356b0((char *)this + 0x20); } };
struct Head { void *head; }; struct M : Head { Inner inner; }; struct T : M {};
struct sub_140ece480 { void *head; T t; ~sub_140ece480(); };
sub_140ece480::~sub_140ece480() {}
