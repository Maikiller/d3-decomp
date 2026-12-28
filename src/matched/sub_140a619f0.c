struct M { ~M(); char p[0x20]; };
struct W { M m; ~W() {} };
struct A { W a; W b; ~A(); };
A::~A() {}
