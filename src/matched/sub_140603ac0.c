extern "C" void sub_140175be0(void*);
struct A { char* p; __int64 n; __int64 cap; ~A(){ if (cap >= 0) { sub_140175be0(p); p = 0; } } };
struct B { char* p; __int64 n; __int64 cap; ~B(){ if (cap >= 0) sub_140175be0(p); } };
struct X { char pad[8]; A a; char pad2[0x28-8-sizeof(A)]; B b; ~X(); };
X::~X(){}
