struct Str { void *d[3]; Str(); Str(const char *); ~Str() noexcept(false); const char *fmt(const char *, ...); };
extern const char g_fmt[]; extern const float g_unused;
struct O { Str f(unsigned char *v); };
Str O::f(unsigned char *v) { float x = (float)*v * 0.3921569f; return Str(Str().fmt(g_fmt, x)); }
