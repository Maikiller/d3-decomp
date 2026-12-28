// sub_14090fb20 -- dtor with member C inside B (no cookie); the matched symbol is ??1A@@ (outer dtor, B and C inlined).
// flags: /O2 /TP /GS- /EHa
typedef void (*FN)(void*,void*,void*);
struct C { FN* vt; char obj[8]; ~C() { vt[0](obj,0,0); } };
struct B { void* p; void* q; C c; ~B() {} };
struct A { void* x; B b; ~A(); };
A::~A() {}
