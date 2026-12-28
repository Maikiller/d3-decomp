#pragma code_seg(".zz")
struct B { virtual ~B(){} };
#pragma code_seg()
struct D : B { char pad[0x60]; D(); virtual ~D(); };
#pragma code_seg(".zz")
__forceinline D::~D(){}
D::D(){}
