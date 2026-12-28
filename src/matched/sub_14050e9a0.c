extern "C" void *const vt_140fd2430[];
struct E { char c[0x18]; ~E() noexcept(false); };
struct F { char c[0x30]; ~F() noexcept(false); };
struct G { char c[0x340]; ~G() noexcept(false); };
struct B { void *vt; char p0[0x470]; E arr[2]; __declspec(code_seg(".aux")) __forceinline ~B() noexcept(false) { vt = (void *)vt_140fd2430; } };
struct D : B { char p1[0xa50 - 0x4a8]; F x; G y; __declspec(code_seg(".aux")) __forceinline ~D() noexcept(false) {} };
#pragma code_seg(".aux")
void aux(D *p) { p->~D(); }
#pragma code_seg()
