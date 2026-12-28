struct B{char p[0x38]; int v;};
struct A{char p0[0x1d0]; int a; char p1[4]; struct B* b; char p2[0x44]; int c;};
int sub_140c8ade0(struct A* s, int* o){ if(!o) return 0x1f; *o = s->a; return 0; }
int sub_140c8ae00(struct A* s, int* o){ if(!s->b) return 0x1e; if(!o) return 0x1f; *o = s->c; return 0; }
int sub_140c8ae30(struct A* s, int* o){ struct B* b; if(!o) return 0x1f; b = s->b; if(!b) return 0x1e; *o = b->v; return 0; }
