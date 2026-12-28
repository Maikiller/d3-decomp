extern "C" void sub_140175be0(void *);
struct sub_14056ae80 { char d[0x18]; ~sub_14056ae80(); };
struct F { char d[0x20]; void (**fn)(void *, void *, int); };
struct H { void (**vt)(void *, void *, int); char s[0x20]; ~H() { (*vt)(s, 0, 0); } };
struct Arr { void *p; __int64 n, cap; ~Arr() { if (cap >= 0) sub_140175be0(p); } };
struct O { __int64 x; void (**vt)(void *, void *, int); char s[0x18]; sub_14056ae80 m; Arr a; ~O(); };
struct G { void (**vt)(void *, void *, int); char s[0x18]; ~G() { (*vt)(s, 0, 0); } };
struct O2 { __int64 x; G g; sub_14056ae80 m; Arr a; ~O2(); };
O2::~O2() {}
