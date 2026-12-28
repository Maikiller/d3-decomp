struct B { B(); ~B(); virtual void v(); };
struct D : B { D(); void Init(); virtual void v(); };
D::D() { Init(); }
