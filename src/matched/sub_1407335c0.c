struct Str { void *d[3]; Str(const char *); ~Str() noexcept(false); void operator=(const Str &); };
extern Str sub_140779e30(int);
extern const char g_141098c70[];
struct O { Str f(int *v); };
Str O::f(int *v) { Str r(g_141098c70); if (*v > 0 && *v < 0x5cd) r = sub_140779e30(*v); return r; }
