#pragma code_seg(".aux")
struct A { __forceinline bool is(int x) { if (x == 0x25) return true; return x == 1; } };
struct B : A { __forceinline bool is(int x) { if (x == 2) return true; return A::is(x); } };
struct S : B { int is(int x); };
#pragma code_seg()
int S::is(int x) { if (x == 0x34) return 1; return B::is(x); }
