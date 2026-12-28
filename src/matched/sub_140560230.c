struct C { char p[0x28]; int a; int pad; int b; };
struct B { char p[0x150]; struct C* c; };
struct O { void* a; struct B* b; };
void sub_1405347d0(struct C*);
void sub_140560000(struct O*, struct C*);
void sub_140560230(struct O* o){ struct C* c=o->b->c; if(c && (c->b==0 || c->a<0xca)){ sub_1405347d0(c); sub_140560000(o,c);} }
