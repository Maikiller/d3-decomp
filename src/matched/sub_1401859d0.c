struct Str { void *d[3]; Str(); Str(const char *); ~Str() noexcept(false); const char *fmt(const char *, ...); };
extern const char *g_14146e288;
struct O { Str f(int *v); };
Str O::f(int *v) { return Str(Str().fmt(g_14146e288, v[0], v[1], (__int64)0, (__int64)0)); }
