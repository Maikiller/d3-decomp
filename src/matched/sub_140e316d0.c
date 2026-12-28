struct X { X(const X&); ~X(); char pad[0x48]; };
struct Y { Y(const Y&); ~Y(); char pad[0x20]; };
#pragma code_seg(".zz")
struct B { B(int,void*); virtual ~B(); int a; void *p; };
struct D : B { X x; int n; int pad_; Y y; D(const D&); };
#pragma code_seg()
D::D(const D &o) : B(o.a,o.p), x(o.x), n(o.n), y(o.y) {}
