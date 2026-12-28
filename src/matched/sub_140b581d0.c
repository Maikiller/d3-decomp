typedef unsigned __int64 u64;
typedef void (*FN)(void *, int, u64);
#pragma code_seg(".aux")
struct M { FN *vt; char d[0x18]; __forceinline ~M() noexcept(false) { FN f = *vt; f(d, 0, 0); } };
struct M0 { FN *vt; char d[0x18]; __forceinline ~M0() { (*vt)(d, 0, 0); } };
struct S { char pad[8]; M0 m0; M m1; ~S(); };
#pragma code_seg()
S::~S() { }  /* sub_140b581d0 */
