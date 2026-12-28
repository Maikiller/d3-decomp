__declspec(dllimport) void *f(void *, void *, void *);
void *s(void *a, void *b, void *c, void *d) { return f(b, c, d); }
