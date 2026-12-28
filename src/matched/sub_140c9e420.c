struct V{unsigned __int64 q[6];}; struct A{char p[0x18]; struct V v;};
int sub_140c9e420(struct A* s, struct V* o){ if(!o) return 0x1f; *o = s->v; return 0; }
