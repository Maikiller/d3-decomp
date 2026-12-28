struct sub_14097cef0 { char d[0x48]; ~sub_14097cef0(); };
typedef void (*Fn)(void *, void *, int);
struct G { Fn *vt; char s[0x18]; ~G() { Fn f = vt[0]; f(s, 0, 0); } };
struct O : sub_14097cef0 { G g; ~O(); };
O::~O() {}
