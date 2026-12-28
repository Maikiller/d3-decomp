struct A{char p[0x11620]; void* v;};
int sub_140c7e450(struct A* s, void** o){ void* v; if(!o) return 0x1f; v = s->v; if(!v){ *o = v; return 0x43; } *o = v; return 0; }
