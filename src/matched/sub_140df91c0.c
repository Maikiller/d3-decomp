struct Ops { void (*manage)(void *, void *, int); };
struct F { Ops *ops; char st[0x10]; ~F() { ops->manage(st, 0, 0); } };
struct M1 { ~M1(); char p[0x38]; };
struct M2 { ~M2(); char c; };
struct S { char p[0x8]; F f; M1 a; M2 b; };
struct A { char p[0x8]; S s; ~A(); };
A::~A() {}
