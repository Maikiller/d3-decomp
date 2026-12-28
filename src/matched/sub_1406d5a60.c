struct D { ~D(); };
#pragma code_seg(".x")
struct C : D { void *owner; int ref; char f0, f1; __forceinline C(void *o) : owner(o), ref(1), f0(0), f1(0) {} };
struct R { void *a, *b, *c; __forceinline R() : a(0), b(0), c(0) {} };
#pragma code_seg()
struct sub_1406d5a60 : C { int id; int z; R r; sub_1406d5a60(int i, void *o); };
sub_1406d5a60::sub_1406d5a60(int i, void *o) : C(o), id(i), z(0) {}
