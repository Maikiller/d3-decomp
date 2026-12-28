extern "C" void sub_14017db80(void *);
struct M { char d[0x18]; __forceinline ~M() { sub_14017db80(this); } };
struct sub_14017db80x { char d[0x18]; ~sub_14017db80x(); };
struct sub_14055e0f0 { sub_14017db80x a; M b, c, d; ~sub_14055e0f0(); };
sub_14055e0f0::~sub_14055e0f0() {}
