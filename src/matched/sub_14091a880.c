#pragma code_seg(".zz")
struct B { virtual ~B(){} };
#pragma code_seg()
struct D : B {  D(); virtual ~D(); };
#pragma code_seg(".zz")
__forceinline D::~D(){}
D::D(){}
