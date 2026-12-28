struct O{virtual void a(); virtual void b(); virtual void c();};
struct M{char p[0x18]; O*c; char q[0x10]; O*b; O*a;};
struct S{char p[0xd8]; M*m;};
void f(S*s){s->m->a->c(); s->m->b->c(); s->m->c->c();}
