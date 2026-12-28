struct Str { void *d[3]; Str(); Str(const char *); ~Str() noexcept(false); const char *fmt(const char *, ...); };
extern const char g_fmt[]; extern const float g_unused;
struct O { Str f(float *v); };
Str O::f(float *v) { return Str(Str().fmt(g_fmt, *v * 206264.8f)); }
