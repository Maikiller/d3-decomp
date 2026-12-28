struct B{char p[0x5d0]; int v;}; struct A{char p[0x20]; struct B* b;};
void sub_140c5a450(struct A* a, int v){ a->b->v = v; }
