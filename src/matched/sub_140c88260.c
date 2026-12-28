struct A{char p[0x28]; void* v; char q[0x18]; unsigned f;};
int sub_140c88260(struct A* s, void* v){ s->v = v; return 0; }
int sub_140c88270(struct A* s, char on){ s->f = on ? (s->f & 0xffffffdf) : (s->f | 0x20); return 0; }
