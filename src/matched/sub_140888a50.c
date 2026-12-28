extern void* vt[];
struct B{ void** p; ~B(); };
struct D:B{ ~D(); };
D::~D(){ p=vt; }
