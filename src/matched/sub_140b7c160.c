void sub_140b98830(void *);
struct __declspec(code_seg(".zzz")) M { void *p; __forceinline ~M() { if (p) sub_140b98830(p); } };
struct B { virtual void f(); char p[0x18]; M m; ~B(); };
B::~B() {}
