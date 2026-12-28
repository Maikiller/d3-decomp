extern char g_140fce128[];
typedef void (*Mgr)(void*, void*, int);
struct sub_140efde40{ char c[0x38]; sub_140efde40(const sub_140efde40&); ~sub_140efde40(); };
struct sub_140934650{ char c[0x30]; sub_140934650(const sub_140934650&); ~sub_140934650(); };
struct Fn{ void* inv; Mgr* mgr; char st[0x10];
 Fn(Fn&& o){ Mgr m=*o.mgr; m(st,o.st,2); inv=o.inv; mgr=o.mgr; o.inv=0; o.mgr=(Mgr*)g_140fce128; } ~Fn(); };
struct I{ Fn fn; sub_140efde40 y; sub_140934650 x; void* b; I(Fn& f, const sub_140934650& x_, const sub_140efde40& y_, void* const& b_):fn(static_cast<Fn&&>(f)),y(y_),x(x_),b(b_){} ~I(); };
struct S{ void* a; I m; S(void* const& a_, void* const& b_, const sub_140934650& x_, const sub_140efde40& y_, Fn& f):a(a_),m(f,x_,y_,b_){} S(const S&); ~S(); };
S sub_140df8f50(void* const& a, void* const& b, void* p0, void* p1, const sub_140934650& x, const sub_140efde40& y, Fn& f){ return S(a,b,x,y,f); }
