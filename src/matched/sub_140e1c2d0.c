struct sub_140992670 { char d[0x38]; ~sub_140992670(); };
typedef void (*Fn)(void *, void *, int);
struct G { Fn *vt; char s[0x18]; ~G() { Fn f = vt[0]; f(s, 0, 0); } };
struct O : sub_140992670 { G g; ~O(); };
O::~O() {}
