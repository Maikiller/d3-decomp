struct sub_140efbeb0 { char d[0x28]; ~sub_140efbeb0(); };
typedef void (*Fn)(void *, void *, int);
struct G { Fn *vt; char s[0x18]; ~G() { Fn f = vt[0]; f(s, 0, 0); } };
struct O : sub_140efbeb0 { G g; ~O(); };
O::~O() {}
