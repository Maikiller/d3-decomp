extern "C" char g_140fc8c20, g_140fc7288;
struct A { char data[0x18]; ~A(); };
struct B { ~B(); };
extern "C" void sub_1401203f0(B *);
extern "C" void sub_14012eaf0(A *);
inline A::~A() { sub_14012eaf0(this); }
inline B::~B() { sub_1401203f0(this); }
struct Base { void *table; ~Base() { table = &g_140fc7288; } };
struct sub_140165540 : Base { void *field; A a; B b; ~sub_140165540(); };
sub_140165540::~sub_140165540() { table = &g_140fc8c20; }
