struct V{char p[0x1f0]; void* v;}; struct A{struct V* vt; char p[0x100]; int n;};
int sub_140c95790(struct A* s, int* o){ if(!o) return 0x1f; *o = s->n; return 0; }
int sub_140c957b0(struct A* s, void** o){ if(s && o){ *o = s->vt->v; return 0; } return 0x1f; }
