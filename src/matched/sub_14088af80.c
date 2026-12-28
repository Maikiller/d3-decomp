extern "C" char g_1410892b0[], g_141089318[], g_1410d7898[];
struct sub_1403ed140 { sub_1403ed140(); ~sub_1403ed140(); char p[0x10]; };
extern "C" void sub_14089a050(void*);
struct B0 { void* volatile vt; B0() { vt = g_1410892b0; } };
struct B1 : B0 { B1() { vt = g_141089318; } };
struct B2 : B1 { B2() { vt = g_1410d7898; } };
struct sub_14088af80 : B2 { sub_1403ed140 m; __int64 a, b; int c; char d[0xc]; __int64 e, f; sub_14088af80(); };
sub_14088af80::sub_14088af80() { a = 0; b = 0; c = 0; e = 0; f = 0; sub_14089a050(this); }
