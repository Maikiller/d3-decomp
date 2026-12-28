void **sub_1401ba3b0(); void sub_140195d30(void *, int); extern void *V[];
struct B { void *vt; ~B(); };
#pragma code_seg(".aux")
struct M { void *p; __forceinline ~M() { if (p != *sub_1401ba3b0()) sub_140195d30(this, 1); } };
#pragma code_seg()
struct S : B { char pad[0xe98]; M m; ~S(); };
S::~S() { vt = V; }
