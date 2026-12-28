struct Str { Str(const char*); ~Str(); void *p; };
extern const char g1[];
struct Q { Str f(); };
Str Q::f() { return Str(g1); }
