struct S { int a; int b; };
extern void F(struct S *, int, int);
extern void H(void);
extern char *g1;
extern void I(void);
void f(char *o) { int x = *(int *)(o + 8); if ((unsigned)x <= 0xc3) { struct S s; s.a = x; s.b = 0; F(&s, 0, 0); } H(); *(int *)(g1 + 0x18) = 0; I(); }
