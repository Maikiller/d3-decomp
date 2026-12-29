extern "C" void sub_140ecd1b0(void *);
struct sub_1409353b0 { char prefix[0x20]; ~sub_1409353b0(); };
struct X { ~X() { sub_140ecd1b0(this); } };
struct Member { X x; ~Member() {} };
struct sub_140ecd2b0 : sub_1409353b0 { Member member; ~sub_140ecd2b0(); };
sub_140ecd2b0::~sub_140ecd2b0() {}
