extern "C" void *const vt_1410572c0[];
extern "C" void sub_140175be0(void *);
void sub_140490500(void *);
void sub_140490580();
struct __declspec(code_seg(".aux")) A { void *p; long long n; long long cap; __declspec(code_seg(".aux")) __forceinline ~A() noexcept(false) { if (cap >= 0) { sub_140175be0(p); p = 0; } } };
struct B { void *vt; char p0[0x18]; A a; __declspec(code_seg(".aux")) __forceinline ~B() noexcept(false) {} };
struct D : B { A b; char p2[0x10]; __declspec(code_seg(".aux")) __forceinline ~D() noexcept(false) { vt = (void *)vt_1410572c0; sub_140490500(this); sub_140490580(); } };
#pragma code_seg(".aux")
void aux(D *p) { p->~D(); }
#pragma code_seg()
