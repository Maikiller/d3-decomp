struct D{char p[0x6a8]; unsigned v;}; struct O{char p[0xb0]; struct D* d; char q[0x104]; unsigned n;}; struct A{struct O* o; char p[0x1e8]; void* v;};
int sub_140c993c0(struct A* s, void* v){ s->v = v; return 0; }
int sub_140c993d0(struct A* s, int reset, unsigned amt){ struct O* o = s->o; unsigned n; if(!reset){ o->n = o->d->v; return 0; } n = o->n; if(!n) return 9; o->n = n > amt ? n - amt : 0; return 0; }
