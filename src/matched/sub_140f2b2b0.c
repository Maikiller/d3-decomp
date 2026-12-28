extern "C" void sub_140f2d290(void *);
struct Base { virtual ~Base(); };
struct M { ~M(); char c; };
struct A : Base { M m; virtual ~A(); };
A::~A() { sub_140f2d290(this); }
