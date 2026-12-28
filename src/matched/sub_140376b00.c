struct O;
struct V{void* p[3]; int (*f)(struct O*);};
struct O{struct V* v;};
struct S{char p0[0x50]; struct O* o;};
int sub_140376b00(struct S* s){ struct O* o = s->o; if(!o) return 0; return o->v->f(o); }
