struct A { int v; };
void F(A*);
void G(A*, void*, int);
struct S { char p[8]; A a; char q[0xc]; char b[1]; };
int f(S *s) { F(&s->a); G(&s->a, s->b, 0x2e38); return s->a.v; }
