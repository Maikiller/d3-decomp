struct sub_14017db80 { char d[0x20]; ~sub_14017db80(); };
struct W { sub_14017db80 y; ~W() {} };
struct B { char header[8]; sub_14017db80 first; char gap[0x20]; W second, third, fourth; ~B() {} };
struct sub_140309390 { B b; ~sub_140309390(); };
sub_140309390::~sub_140309390() {}
