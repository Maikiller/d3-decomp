struct B { virtual void v(); ~B(); };
struct S : B { virtual void v(); void sub_14051c430(); ~S(); };
S::~S() { sub_14051c430(); }
