struct sub_14017db80 { char d[0x18]; ~sub_14017db80(); };
struct sub_1401ff980 { char d[0x2d0]; ~sub_1401ff980(); };
struct W { sub_1401ff980 m; ~W() {} };
struct O { char p[8]; sub_14017db80 a; sub_14017db80 b; sub_1401ff980 c; W w; ~O(); };
O::~O() {}
