struct A{char p[0x6a8]; unsigned a; unsigned b;};
int sub_140c7e1f0(struct A* s, unsigned* x, unsigned* y){ if(x) *x = s->a; if(y) *y = s->b / s->a; return 0; }
