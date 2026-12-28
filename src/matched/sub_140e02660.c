struct Ops { void (*manage)(void *, void *, int); };
struct F { Ops *ops; char st[0x10]; ~F() { ops->manage(st, 0, 0); } };
struct M3 { ~M3(); char p[0x18]; };
struct M2 { ~M2(); char p[0x28]; };
struct M1 { ~M1(); char c; };
struct A { char p[0x8]; F f; M3 c; M2 b; M1 a; ~A(); };
A::~A() {}
