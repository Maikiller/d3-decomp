struct sub_14017db80 { char d[0x18]; ~sub_14017db80(); };
struct sub_1401ff980 { char d[8]; ~sub_1401ff980(); };
struct W { char pad[0x28]; sub_14017db80 a; char gap[0x10]; ~W() {} };
struct Inner { W w; sub_14017db80 b; char g[8]; sub_14017db80 c; ~Inner() {} };
struct sub_1405e2ea0 { void *h; Inner in; sub_14017db80 s; char gap[0x10]; sub_1401ff980 t; ~sub_1405e2ea0(); };
sub_1405e2ea0::~sub_1405e2ea0() {}
