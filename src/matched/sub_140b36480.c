struct O;
struct V{void* p[7]; char (*f)(struct O*);};
struct O{struct V* v;};
struct S{char p0[0xc88]; unsigned char t; char p1[7]; struct O* o;};
char sub_140b36480(struct S* s){ if(s->t == 4) return 4; return s->o->v->f(s->o); }
