extern "C" void sub_1403a7370(void *, int, int);
struct F { int f; ~F() { f = 0x1; } };
struct __declspec(novtable) P { virtual void v(); char d[0x70]; ~P() { sub_1403a7370(this, 0x10, 0); } };
struct __declspec(novtable) X : F, P { ~X(); };
X::~X() {}
void sub_1403d9d90(X *p) { p->~X(); }
