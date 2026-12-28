struct X{char p[0x30]; int f;}; struct Y{char p[0x10788]; struct X* x;};
struct A{char p0[0x5f]; char c; char p1[0x50]; struct Y* y;};
int sub_140c98ac0(struct A* s, char c, char en){ if(en && c != s->c) s->y->x->f = 1; s->c = c; return 0; }
