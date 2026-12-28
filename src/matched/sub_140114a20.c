#pragma code_seg(".zz")
struct X { ~X(); char pad[0x28]; };
struct Ptr { X *p; __forceinline ~Ptr(){ delete p; } };
struct B { virtual ~B(){} };
#pragma code_seg()
struct D : B { char pad[0x20-8]; Ptr p;  D(); __forceinline virtual ~D() = default; };
#pragma code_seg(".zz")
D::D(){}
