struct B { virtual void v(); ~B(); };
struct S : B { virtual void v(); void sub_140517bc0(); ~S(); };
S::~S() { sub_140517bc0(); }
