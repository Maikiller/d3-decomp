extern "C" void sub_140c1cfa0(void*, void*, int, int, int, int); extern "C" void sub_140c158e0(void*);
struct B { B(void* x, int a, int b){ sub_140c1cfa0(this, x, 0x150, 8, a, b); } ~B(); };
struct M { M(){ sub_140c158e0(this); } ~M(); char c[8]; };
struct S : B { char pad[0x98]; M m; S(void* x, int a, int b); };
S::S(void* x, int a, int b) : B(x, a, b) {}
