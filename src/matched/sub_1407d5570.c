void fr(void*);
#pragma code_seg(".zz")
struct B { virtual ~B(); char pad[0x48]; };
struct D : B { void *p; virtual ~D(); };
#pragma code_seg()
D::~D(){ fr(p); }
