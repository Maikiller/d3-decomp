extern "C" void sub_140b78120(void *);
struct M { char d[0x18]; __forceinline ~M() { sub_140b78120(this); } };
struct sub_140b78120x { char d[0x18]; ~sub_140b78120x(); };
struct sub_140bc0e00 { sub_140b78120x a; M b, c, d; ~sub_140bc0e00(); };
sub_140bc0e00::~sub_140bc0e00() {}
