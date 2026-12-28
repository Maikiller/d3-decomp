struct Str { void *d[4]; Str(); ~Str() noexcept(false); };
struct T { void *d[10]; T(void *, void *); ~T() noexcept(false); };
struct O { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(T &, Str &, void *); void f(void *a, void *b); };
void O::f(void *a, void *b) { Str s; T t(a, b); v6(t, s, b); }
