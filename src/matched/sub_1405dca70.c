struct S{ char p[16]; S(); ~S(); };
struct C{ S m(); };
S C::m(){ return S(); }
