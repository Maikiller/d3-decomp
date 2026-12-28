struct B { B(); ~B(); virtual void v(); };
struct S : B { virtual void v(); S(); };
S::S() {}
