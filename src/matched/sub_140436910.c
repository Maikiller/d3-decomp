extern "C" void *const vt_141053bb0[];
extern "C" void sub_140175be0(void *);
void sub_140437770(void *);
void sub_1404376c0();
struct __declspec(code_seg(".aux")) A { void *p; long long n; long long cap; __declspec(code_seg(".aux")) __forceinline ~A() noexcept(false) { if (cap >= 0) { sub_140175be0(p); p = 0; } } };
struct B { void *vt; A a; __declspec(code_seg(".aux")) __forceinline ~B() noexcept(false) {} };
struct D : B { A b; char p2[0x30]; __declspec(code_seg(".aux")) __forceinline ~D() noexcept(false) { vt = (void *)vt_141053bb0; sub_140437770(this); sub_1404376c0(); } };
#pragma code_seg(".aux")
void aux(D *p) { p->~D(); }
#pragma code_seg()
