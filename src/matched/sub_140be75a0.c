struct sub_140b78120 { char d[0x18]; ~sub_140b78120(); };
extern "C" void sub_140b78120_(void *);
struct Y { char d[0x18]; ~Y() { ((sub_140b78120 *)this)->~sub_140b78120(); } };
struct W { Y y; ~W() {} };
struct sub_140be75a0 { char header[0x10]; sub_140b78120 first; W second; ~sub_140be75a0(); };
sub_140be75a0::~sub_140be75a0() {}
