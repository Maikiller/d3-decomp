extern "C" char g_140fe6110[];
struct sub_14017db80 { ~sub_14017db80(); char p[0x20]; };
struct I { void* vt; char p[0x10]; sub_14017db80 a; sub_14017db80 b; ~I() { vt = g_140fe6110; } };
struct W { char p[0x98]; I in; };
struct sub_140552f50 { W w; ~sub_140552f50(); };
sub_140552f50::~sub_140552f50() {}
