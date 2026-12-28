struct A { char p[8]; unsigned a, b, c; };
extern void callee(unsigned, unsigned, unsigned);
void sub_1404c0050(struct A *p) { callee(p->a, p->b, p->c); }
