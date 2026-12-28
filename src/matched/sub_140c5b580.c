struct B{char p[0x5d0]; int v; int w;}; struct A{char p[0x20]; struct B* b;};
void sub_140c5b580(struct A* a, int v, int w){ struct B* b = a->b; b->v = v; if(!v) b->w = w; }
