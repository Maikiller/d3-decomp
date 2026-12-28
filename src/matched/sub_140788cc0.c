extern "C" void sub_1407c37e0(void *);
struct Base { virtual ~Base(); };
struct M { ~M(); char c; };
struct A : Base { M m; virtual ~A(); };
A::~A() { sub_1407c37e0(this); }
