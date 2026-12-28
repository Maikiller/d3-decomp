struct sub_140992ab0 { char d[0x48]; ~sub_140992ab0(); };
typedef void (*Fn)(void *, void *, int);
struct G { Fn *vt; char s[0x18]; ~G() { Fn f = vt[0]; f(s, 0, 0); } };
struct O : sub_140992ab0 { G g; ~O(); };
O::~O() {}
