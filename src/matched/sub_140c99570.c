struct C{char p[0x58]; void* v; char q[0x1c]; unsigned char f;};
struct B{char p[0x10]; struct C* c;};
struct S{char p0[0x60]; struct B* b; char p1[0x18]; void* out; char p2[0x128]; short t;};
int sub_140c99570(struct S* s){ void* v = 0; if(s->t == 1){ struct C* c = s->b->c; if(!(c->f & 4)) v = c->v; } s->out = v; return 0; }
