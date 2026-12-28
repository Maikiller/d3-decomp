struct sub_14097ceb0 { char d[0x40]; ~sub_14097ceb0(); };
typedef void (*Fn)(void *, void *, int);
struct G { Fn *vt; char s[0x18]; ~G() { Fn f = vt[0]; f(s, 0, 0); } };
struct O : sub_14097ceb0 { G g; ~O(); };
O::~O() {}
