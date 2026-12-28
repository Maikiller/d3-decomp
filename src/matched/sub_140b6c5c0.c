typedef unsigned __int64 u64;
typedef void (*FN)(void *, int, u64);
#pragma code_seg(".aux")
struct M { FN *vt; char d[0x18]; __forceinline ~M() { (*vt)(d, 0, 0); } };
struct B { char pad[0x20]; M m; };
struct S : B { ~S(); };
#pragma code_seg()
S::~S() { }  /* sub_140b6c5c0 */
