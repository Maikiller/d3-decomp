#pragma code_seg(".x")
struct L { unsigned long long n; void *a, *b; L() { n = 8; b = 0; a = 0; } ~L(); };
struct B { L l; float f; B() : f(1.0f) {} ~B(); };
struct Lst { void *c; void *prev, *next; void *e; Lst() : c(0) { prev = this; next = this; e = 0; } ~Lst(); };
struct W { Lst l; W() {} ~W(); };
struct X { B y; X() {} ~X(); };
struct M { X y; W l; M() {} ~M(); };
struct sub_140ed1da0 { B x; M m; sub_140ed1da0(); };
#pragma code_seg()
sub_140ed1da0::sub_140ed1da0() {}
