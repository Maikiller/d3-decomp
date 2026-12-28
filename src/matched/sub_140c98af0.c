struct X{char p[0x30]; int f;}; struct Y{char p[0x10788]; struct X* x;};
struct A{char p0[0x5c]; unsigned short f; char p1[0x52]; struct Y* y;};
int sub_140c98af0(struct A* s, unsigned char on){ unsigned char cur = s->f & 1; if(on != cur) s->y->x->f = 1; s->f = on ? (s->f | 1) : (s->f & 0xfffe); return 0; }
