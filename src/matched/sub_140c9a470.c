struct A{char p[0x88]; void* v;};
int sub_140c9a470(struct A* s, void** o){ if(!o) return 0x1f; *o = s->v; return 0; }
