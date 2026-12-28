struct A{char p0[0x1d8]; void* b; char p1[0x50]; int v;};
int sub_140c8adb0(struct A* s, int* o){ if(!o) return 0x1f; if(!s->b) return 0x1e; *o = s->v; return 0; }
