extern "C" void sub_140959280(void *), sub_14071ec60(void *), sub_14056ae80(void *), sub_140af6cf0(void *), sub_140af5fe0(void *);
extern "C" char g_14112b3a8[];
struct Base { void *vt; ~Base(); };
struct M8 { char d[0x18]; ~M8() { sub_140af6cf0(this); } };
struct M20 { char d[0x28]; ~M20() { sub_14056ae80(this); } };
struct M48 { char d[8]; ~M48() { sub_14071ec60(this); } };
struct sub_140953f50 : Base { M8 a; M20 b; M48 c; ~sub_140953f50(); };
sub_140953f50::~sub_140953f50() { vt = g_14112b3a8; sub_140959280(this); }
