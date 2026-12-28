struct Ops { void (*manage)(void *, void *, int); };
struct F { Ops *ops; char st[0x10]; ~F() { void (*fn)(void *, void *, int) = ops->manage; fn(st, 0, 0); } };
struct X { ~X(); char p[0x30]; };
struct A { char p[0x8]; X x; F f; ~A(); };
A::~A() {}
