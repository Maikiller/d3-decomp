extern void F(void *, const char *);
__declspec(dllimport) double D(const char *);
struct S { float x; int p; char m[0x18]; int t; };
void f(struct S *d, const char *s) { F((char *)d + 8, s); d->x = (float)D(s); d->t = 6; }
