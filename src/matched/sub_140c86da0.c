struct A{char p[0x28]; void* v; char q[0x18]; unsigned f;};
int sub_140c86da0(struct A* s, void** o){ if(!o) return 0x1f; *o = s->v; return 0; }
int sub_140c86dc0(struct A* s, unsigned char* o){ if(!o) return 0x1f; *o = !((s->f >> 5) & 1); return 0; }
