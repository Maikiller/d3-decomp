extern char g_141159618[];
extern char *g_14140f2f8;
struct Str { char *p; ~Str(); };
extern "C" Str sub_140a7d6f0(const char *, ...);
Str sub_140a6f6d0() { return sub_140a7d6f0(g_141159618, g_14140f2f8); }
