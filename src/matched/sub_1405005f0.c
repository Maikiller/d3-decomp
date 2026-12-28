#pragma code_seg(".aux")
struct A { __forceinline bool is(int x) { if (x == 0x25) return true; return x == 1; } };
struct B : A { __forceinline bool is(int x) { if (x == 2) return true; return A::is(x); } };
struct D : B { __forceinline bool is(int x) { if (x == 4) return true; return B::is(x); } };
struct S : D { int is(int x); };
#pragma code_seg()
int S::is(int x) { if (x == 0xe) return 1; return D::is(x); }
