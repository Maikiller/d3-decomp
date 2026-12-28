struct O;
struct V{void* p[24]; char (*f)(struct O*);};
struct O{struct V* v;};
struct S{char p0[0x20]; struct O* o;};
char sub_140bbcb50(struct S* s){ struct O* o = s->o; if(!o) return 0; return o->v->f(o); }
