struct I{int type; char p[0x2c]; int id;};
struct B{char p[0x60]; int n; struct I** items;};
struct S{char p[0xf0]; struct B* b;};
int sub_140c94c80(struct S* s, int id, int* o){ int i; for(i = 0; i < (s->b ? s->b->n : 0); i++){ struct I* it = s->b->items[i]; if(it->type == 3 && it->id == id){ if(o) *o = i; return 0; } } if(o) *o = -1; return 0x1f; }
