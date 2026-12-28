struct B{char p[0x10]; void* v;}; struct A{struct B* b;};
void* sub_140c94c00(struct A* s){ struct B* b = s->b; if(!b) return b; return b->v; }
