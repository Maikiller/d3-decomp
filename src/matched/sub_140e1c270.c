struct sub_140992870 { char d[0x30]; ~sub_140992870(); };
typedef void (*Fn)(void *, void *, int);
struct G { Fn *vt; char s[0x18]; ~G() { Fn f = vt[0]; f(s, 0, 0); } };
struct O : sub_140992870 { G g; ~O(); };
O::~O() {}
