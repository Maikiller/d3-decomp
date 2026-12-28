extern "C" void sub_1401d33d0(void *, int, int);
struct F { int f; ~F() { f = 0x1; } };
struct __declspec(novtable) P { virtual void v(); char d[0x70]; ~P() { sub_1401d33d0(this, 0x10, 0); } };
struct __declspec(novtable) X : F, P { ~X(); };
X::~X() {}
void sub_1406dc1e0(X *p) { p->~X(); }
