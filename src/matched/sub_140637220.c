struct sub_1401ff980 { char d[0x2d0]; ~sub_1401ff980(); };
struct sub_14017db80 { char d[0x18]; ~sub_14017db80(); };
struct K : sub_1401ff980 { sub_14017db80 t; __forceinline ~K() {} };
struct R { K k; __forceinline ~R() {} };
void sub_140637220(R *p) { if (*((char *)p + 0x2e8)) p->~R(); }
