typedef struct O O; struct V { char p[0x48]; void (*f)(O *, int); }; struct O { struct V *vt; };
struct S { void *a; O *o; };
void sub_1401e6cb0(O *);
void sub_140207a60(struct S *s) { sub_1401e6cb0(s->o); s->o->vt->f(s->o, 1); }
