#pragma code_seg(".x")
inline void *operator new(unsigned long long, void *p) { return p; }
struct L { unsigned long long n; void *a, *b; L() { n = 8; b = 0; a = 0; } ~L(); };
struct B { L l; float f; B() : f(1.0f) {} ~B(); };
struct D { B x; D() {} };
#pragma code_seg()
extern "C" D *sub_140ed3f90(D *p) { return new (p) D(); }
