int sub_14019cd20(void *); void *sub_140197f60(void *); void sub_1403be170(void *); extern void *V[];
struct B { void *vt; };
struct M1 { char c[0xe8]; ~M1(); };
#pragma code_seg(".aux")
struct M2 { __forceinline ~M2() { if (sub_14019cd20(this)) sub_1403be170(sub_140197f60(this)); } char c; };
#pragma code_seg()
struct S : B { char pad[0xa30]; M1 a; M2 b; ~S(); };
S::~S() { vt = V; }
