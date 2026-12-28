extern void *g;
void *F(void*, int, int);
struct S { int a; void *p; };
S *f(S *s, int x) { s->a = 1; if (x != -1) s->p = F(g, x, 0); else s->p = 0; return s; }
