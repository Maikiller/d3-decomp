struct X { void close(); };
#pragma code_seg(".zz")
struct B { virtual ~B(){} };
#pragma code_seg()
struct D : B { X x; char pad[0x128-9]; bool open; char pad2[7]; D(); virtual ~D(); };
#pragma code_seg(".zz")
__forceinline D::~D(){ if(open) x.close(); }
D::D(){}
