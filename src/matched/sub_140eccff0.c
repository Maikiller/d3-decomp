#pragma code_seg(".x")
struct L { unsigned long long n; void *a, *b; L() { n = 8; b = 0; a = 0; } ~L(); };
struct B { L l; float f; B() : f(1.0f) {} ~B(); };
struct sub_140eccff0 { B x; B y; sub_140eccff0(); };
#pragma code_seg()
sub_140eccff0::sub_140eccff0() {}
