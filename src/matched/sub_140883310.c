extern "C" void sub_140885d80(void *);
struct Base { virtual ~Base(); };
struct M { ~M(); char c; };
struct A : Base { M m; virtual ~A(); };
A::~A() { sub_140885d80(this); }
