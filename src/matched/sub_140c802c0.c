struct A{char p0[8]; char f; char p1[0x115f3]; int v;};
int sub_140c802c0(struct A* s, int v){ if(v < 0) return 0x1f; if(s->f) return 0x1b; s->v = v; return 0; }
