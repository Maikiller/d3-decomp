struct M { ~M(); char p[0x20]; };
struct S { M a; M b; };
struct A { S s; ~A(); };
A::~A() {}
