struct C { char p[0x28]; int a; };
struct B { char p[0x150]; struct C* c; };
struct O { void* a; struct B* b; };
int sub_1404a1100(struct C*);
void sub_1404a3160(struct B*);
void sub_140533950(struct O*, int, int);
void sub_140614070(struct O* o){ struct B* b=o->b; if(b->c && b->c->a>=0xc8 && !sub_1404a1100(b->c)){ sub_1404a3160(b); sub_140533950(o,0,0);} }
