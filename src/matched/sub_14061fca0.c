struct C { char p[0x8c]; unsigned int f; }; struct B { char p[0x150]; C* c; }; struct O { void* a; B* b; };
int sub_1404a1170(B*);
static __forceinline bool g(O* o){ return sub_1404a1170(o->b) && o->b->c && (o->b->c->f & 0x100000); }
int sub_14061fca0(O* o){ if(g(o)) return 1; return 0; }
