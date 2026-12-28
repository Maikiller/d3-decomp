struct B{char p[40]; void* v;}; struct A{char p[0x1d8]; struct B* b;};
int sub_140c8acb0(struct A* s, void** o){ struct B* b; if(!o) return 0x1f; b = s->b; if(!b){ *o = b; return 0x1e; } *o = b->v; return 0; }
