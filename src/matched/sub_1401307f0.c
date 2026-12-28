#pragma code_seg(".zz")
struct O { virtual ~O(); };
struct B { virtual ~B(); char pad[8]; };
#pragma code_seg()
struct D : B { O *p; char pad2[8]; D(); virtual ~D(); };
#pragma code_seg(".zz")
__forceinline D::~D(){ delete p; }
D::D(){}
