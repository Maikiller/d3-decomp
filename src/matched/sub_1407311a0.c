struct Str { void *d[3]; Str(const char *, float); ~Str() noexcept(false); const char *c_str(); };
extern const float g_unused;
struct O { virtual void a(); virtual void b(); virtual void c(); virtual Str get(); Str f(int *v); };
Str O::f(int *v) { float x = (float)*v * 0.016666668f; Str t = get(); return Str(t.c_str(), x); }
