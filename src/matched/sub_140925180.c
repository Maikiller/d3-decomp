int RA(void*); __declspec(nothrow) void RB(void*);
struct __declspec(code_seg(".oth")) B { void* p; __forceinline ~B(){ if (p) RB(p); } };
struct __declspec(code_seg(".oth")) S { void* a; B b; };
S Mk(void*);
int f(void* o){ S s = Mk(o); return s.a ? RA(s.a) : 0x3f4; }
