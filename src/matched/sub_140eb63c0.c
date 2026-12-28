__declspec(dllimport) void *f(void *, void *);
extern void *m(void *, int, unsigned __int64);
void *s(void *a, void *b, void *c, int d) {
    void *r = f(b, c);
    if (r && d) { m(r, 0, (unsigned __int64)b); }
    return r;
}
