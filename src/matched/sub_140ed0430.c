extern "C" void sub_1409356b0(void *);
struct sub_1409353b0 { ~sub_1409353b0(); };
struct X { ~X() { sub_1409356b0(this); } };
struct H { char pad[0x20]; X x; ~H() {} };
struct sub_140ed0430 : sub_1409353b0 { H h; ~sub_140ed0430(); };
sub_140ed0430::~sub_140ed0430() {}
