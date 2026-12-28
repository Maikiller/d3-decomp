void RA(void*); __declspec(nothrow) void RB(void*);
struct __declspec(code_seg(".oth")) B { void* p; __forceinline ~B(){ if (p) RB(p); } };
struct __declspec(code_seg(".oth")) S { void* a; B b; __forceinline ~S() noexcept(false){ if (a) RA(a); } };
S Mk(void*);
void f(void* o){ S s = Mk(o); }
