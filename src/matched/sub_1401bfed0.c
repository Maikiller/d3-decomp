extern "C" char g_140fd2430[];
struct sub_14017db80 { ~sub_14017db80(); char p[0x18]; };
struct B { void* vt; char p[0x470]; sub_14017db80 arr[2]; ~B() { vt = g_140fd2430; } };
struct sub_1401bfed0 : B { char q[0xa50 - 0x4a8]; sub_14017db80 m1; char r[0x18]; sub_14017db80 m2; ~sub_1401bfed0(); };
sub_1401bfed0::~sub_1401bfed0() {}
