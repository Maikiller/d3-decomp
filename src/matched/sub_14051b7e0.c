extern void *vt_14105edd8[];
struct MB { ~MB(); };
#pragma code_seg(".helper")
struct M : MB { char x[8]; __forceinline ~M() {} };
#pragma code_seg()
struct B { ~B(); void *vt; };
struct D : B { char pad[0xa58]; M m; ~D(); };

D::~D() { vt = vt_14105edd8; }
