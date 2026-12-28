struct Str { void *d[3]; Str(); Str(const char *); ~Str() noexcept(false); const char *fmt(const char *, ...); };
extern const char g_fmt[]; extern const float g_unused;
struct O { Str f(int *v); };
Str O::f(int *v) { float x = (float)*v * 0.016666668f; return Str(Str().fmt(g_fmt, x)); }
