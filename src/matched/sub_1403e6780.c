extern void F(int);
extern void G(__int64 *, int, int);
extern void H(void);
void f(int a) { F(a); if (a) { __int64 v = 0x53; G(&v, 0, 0); } H(); }
