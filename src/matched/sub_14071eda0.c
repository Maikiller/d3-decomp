extern "C" void sub_14072d350(void *);
struct Base { virtual ~Base(); };
struct M { ~M(); char c; };
struct A : Base { M m; virtual ~A(); };
A::~A() { sub_14072d350(this); }
