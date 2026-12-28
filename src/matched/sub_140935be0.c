extern "C" void sub_14094cc20(void *);
struct Base { virtual ~Base(); };
struct M { ~M(); char c; };
struct A : Base { M m; virtual ~A(); };
A::~A() { sub_14094cc20(this); }
