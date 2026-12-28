struct sub_14097d070 { char d[0x30]; ~sub_14097d070(); };
typedef void (*Fn)(void *, void *, int);
struct G { Fn *vt; char s[0x18]; ~G() { Fn f = vt[0]; f(s, 0, 0); } };
struct O : sub_14097d070 { G g; ~O(); };
O::~O() {}
