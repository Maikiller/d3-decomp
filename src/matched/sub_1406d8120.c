struct D { ~D(); };
#pragma code_seg(".x")
struct M : D { unsigned long long n; void *a; void *b; float f; __forceinline M() { n = 8; b = 0; a = 0; f = 1.0f; } };
struct C : D { void *owner; int ref; char f0, f1; __forceinline C(void *o) : owner(o), ref(1), f0(0), f1(0) {} };
#pragma code_seg()
struct sub_1406d8120 : C { M m; int x, y; sub_1406d8120(int i, int j, void *o); };
sub_1406d8120::sub_1406d8120(int i, int j, void *o) : C(o), x(i), y(j) {}
