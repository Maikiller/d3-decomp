extern "C" void sub_14086a5d0(void *);
struct Base { virtual ~Base(); };
struct M { ~M(); char p[0x28]; };
struct S { ~S(); char p[0x20]; };
struct A : Base { M m; S a; S b; virtual ~A(); };
A::~A() { sub_14086a5d0(this); }
