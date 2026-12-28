struct Str { void *d[3]; Str(); Str(const char *); ~Str() noexcept(false); const char *fmt(const char *, ...); const char *c_str(); };
extern const char g_fmt[];
struct O : Str { Str f(); };
Str O::f() { return Str(Str().fmt(g_fmt, c_str())); }
